//! TinyASR Voice Engine - companion process for the TinyASR Voice Windhawk mod.
//!
//! Communicates over stdin/stdout with newline-delimited commands and JSON events.
//! Also supports standalone CLI modes:
//!   --download <model_id> [--models-dir <dir>]
//!   --wav <path.wav> --model <model_id> --lang <lang> [--models-dir <dir>] [--threads <n>] [--beam <n>]
//!   --list-devices
//!   --serve [--models-dir <dir>]  (default)

mod audio;

use std::env;
use std::fs::{self, File};
use std::io::{self, BufReader, Read, Write};
use std::path::{Path, PathBuf};
use std::process::{Command, Stdio};
use std::sync::mpsc::{self, Receiver, Sender, TryRecvError};
use std::thread;
use std::time::{Duration, Instant};

use flate2::read::GzDecoder;
use tinyasr::{Event, Models, Options, Session, Word};

const HF_BASE_URL: &str = "https://huggingface.co/TelegramMessenger/TinyASR/resolve/main/models";
const GH_BASE_URL: &str = "https://raw.githubusercontent.com/dkaraush/tinyasr/main/models";
const VAD_FILE: &str = "silero_vad.onnx";
const VAD_GZ: &str = "silero_vad.onnx.gz";
const DEFAULT_MODEL: &str = "en-ru-uk";

#[cfg(windows)]
const CREATE_NO_WINDOW: u32 = 0x0800_0000;

fn default_models_dir() -> PathBuf {
    if let Ok(local) = env::var("LOCALAPPDATA") {
        PathBuf::from(local).join("TinyASR").join("models")
    } else if let Ok(profile) = env::var("USERPROFILE") {
        PathBuf::from(profile).join(".tinyasr").join("models")
    } else {
        PathBuf::from("models")
    }
}

fn json_esc(s: &str, out: &mut String) {
    out.push('"');
    for c in s.chars() {
        match c {
            '"' => out.push_str("\\\""),
            '\\' => out.push_str("\\\\"),
            '\n' => out.push_str("\\n"),
            '\r' => out.push_str("\\r"),
            '\t' => out.push_str("\\t"),
            c if (c as u32) < 0x20 => {
                out.push_str(&format!("\\u{:04x}", c as u32));
            }
            c => out.push(c),
        }
    }
    out.push('"');
}

fn json_str(s: &str) -> String {
    let mut o = String::with_capacity(s.len() + 2);
    json_esc(s, &mut o);
    o
}

fn emit(line: &str) {
    let stdout = io::stdout();
    let mut handle = stdout.lock();
    let _ = handle.write_all(line.as_bytes());
    let _ = handle.write_all(b"\n");
    let _ = handle.flush();
}

fn emit_status(state: &str, detail: &str) {
    emit(&format!(
        "{{\"type\":\"status\",\"state\":{},\"detail\":{}}}",
        json_str(state),
        json_str(detail)
    ));
}

fn emit_error(msg: &str) {
    emit(&format!("{{\"type\":\"error\",\"message\":{}}}", json_str(msg)));
}

fn words_json(ws: &[Word], out: &mut String) {
    out.push('[');
    for (i, w) in ws.iter().enumerate() {
        if i > 0 {
            out.push(',');
        }
        out.push_str("{\"text\":");
        json_esc(&w.text, out);
        out.push_str(&format!(",\"start\":{:.2},\"end\":{:.2}", w.start, w.end));
        if w.join {
            out.push_str(",\"join\":true");
        }
        out.push('}');
    }
    out.push(']');
}

fn events_json(ev: &[Event]) -> String {
    let mut o = String::from("[");
    for (i, e) in ev.iter().enumerate() {
        if i > 0 {
            o.push(',');
        }
        match e {
            Event::Commit(w) => {
                o.push_str("{\"type\":\"commit\",\"words\":");
                words_json(w, &mut o);
                o.push('}');
            }
            Event::Replace(w) => {
                o.push_str("{\"type\":\"replace\",\"words\":");
                words_json(w, &mut o);
                o.push('}');
            }
            Event::Partial { open, tail } => {
                o.push_str("{\"type\":\"partial\",\"open\":");
                words_json(open, &mut o);
                o.push_str(",\"tail\":");
                words_json(tail, &mut o);
                o.push('}');
            }
            Event::Eou { at, p } => {
                o.push_str(&format!("{{\"type\":\"eou\",\"at\":{at:.2},\"p\":{p:.3}}}"));
            }
        }
    }
    o.push(']');
    o
}

fn is_valid_model_id(id: &str) -> bool {
    !id.is_empty()
        && id.len() <= 64
        && id
            .bytes()
            .all(|b| b.is_ascii_alphanumeric() || b == b'-' || b == b'_')
}

fn model_paths(models_dir: &Path, model_id: &str) -> (PathBuf, PathBuf) {
    (
        models_dir.join(format!("{model_id}.tzf")),
        models_dir.join(VAD_FILE),
    )
}

fn find_curl_exe() -> String {
    let sys = PathBuf::from(r"C:\Windows\System32\curl.exe");
    if sys.exists() {
        sys.to_string_lossy().into_owned()
    } else {
        "curl.exe".to_string()
    }
}

fn fetch_content_length(curl: &str, url: &str) -> Option<u64> {
    let mut cmd = Command::new(curl);
    cmd.args(["-sSLI", "--max-time", "15", url])
        .stdin(Stdio::null())
        .stdout(Stdio::piped())
        .stderr(Stdio::null());
    #[cfg(windows)]
    {
        use std::os::windows::process::CommandExt;
        cmd.creation_flags(CREATE_NO_WINDOW);
    }
    let out = cmd.output().ok()?;
    let text = String::from_utf8_lossy(&out.stdout);
    let mut last_len = None;
    for line in text.lines() {
        if let Some((k, v)) = line.split_once(':') {
            if k.trim().eq_ignore_ascii_case("content-length") {
                if let Ok(n) = v.trim().parse::<u64>() {
                    if n > 0 {
                        last_len = Some(n);
                    }
                }
            }
        }
    }
    last_len
}

fn download_file_with_progress(
    url: &str,
    dest_gz: &Path,
    label: &str,
    base_pct: u32,
    span_pct: u32,
    fallback_size: u64,
    progress_cb: &dyn Fn(u32, &str, u64, u64),
) -> Result<(), String> {
    let curl = find_curl_exe();
    let total = fetch_content_length(&curl, url).unwrap_or(fallback_size);

    let tmp = dest_gz.with_extension("gz.part");
    let _ = fs::remove_file(&tmp);

    let mut cmd = Command::new(&curl);
    cmd.args([
        "-sSLf",
        "--retry",
        "3",
        "--retry-delay",
        "1",
        "--connect-timeout",
        "20",
        "-o",
        &tmp.to_string_lossy(),
        url,
    ])
    .stdin(Stdio::null())
    .stdout(Stdio::null())
    .stderr(Stdio::piped());
    #[cfg(windows)]
    {
        use std::os::windows::process::CommandExt;
        cmd.creation_flags(CREATE_NO_WINDOW);
    }

    let mut child = cmd
        .spawn()
        .map_err(|e| format!("Failed to start curl for download: {e}"))?;

    progress_cb(base_pct, label, 0, total);
    loop {
        match child.try_wait() {
            Ok(Some(status)) => {
                if status.success() {
                    let final_sz = fs::metadata(&tmp).map(|m| m.len()).unwrap_or(0);
                    if final_sz < 1024 {
                        let _ = fs::remove_file(&tmp);
                        return Err(format!("Downloaded file {label} is unexpectedly tiny ({final_sz} bytes)"));
                    }
                    let _ = fs::remove_file(dest_gz);
                    fs::rename(&tmp, dest_gz)
                        .map_err(|e| format!("Failed to finalize download {label}: {e}"))?;
                    progress_cb(base_pct + span_pct, label, final_sz, final_sz.max(total));
                    return Ok(());
                } else {
                    let mut err = String::new();
                    if let Some(mut se) = child.stderr.take() {
                        let _ = se.read_to_string(&mut err);
                    }
                    let _ = fs::remove_file(&tmp);
                    return Err(format!(
                        "curl failed ({status}) for {label}: {}",
                        err.trim()
                    ));
                }
            }
            Ok(None) => {
                let cur = fs::metadata(&tmp).map(|m| m.len()).unwrap_or(0);
                let frac = if total > 0 {
                    (cur as f64 / total as f64).clamp(0.0, 0.99)
                } else {
                    0.0
                };
                let pct = base_pct + (frac * span_pct as f64) as u32;
                progress_cb(pct, label, cur, total);
                thread::sleep(Duration::from_millis(120));
            }
            Err(e) => {
                let _ = child.kill();
                let _ = fs::remove_file(&tmp);
                return Err(format!("Error waiting for download {label}: {e}"));
            }
        }
    }
}

fn gunzip_file(src_gz: &Path, dst: &Path) -> Result<u64, String> {
    let tmp = dst.with_extension("tmp");
    let _ = fs::remove_file(&tmp);
    let fin = File::open(src_gz).map_err(|e| format!("Cannot open {}: {e}", src_gz.display()))?;
    let mut decoder = GzDecoder::new(BufReader::with_capacity(256 * 1024, fin));
    let fout = File::create(&tmp).map_err(|e| format!("Cannot create {}: {e}", tmp.display()))?;
    let mut writer = io::BufWriter::with_capacity(256 * 1024, fout);
    let bytes = io::copy(&mut decoder, &mut writer)
        .map_err(|e| {
            let _ = fs::remove_file(&tmp);
            format!("Decompression failed for {}: {e}", src_gz.display())
        })?;
    writer
        .flush()
        .map_err(|e| format!("Flush failed for {}: {e}", tmp.display()))?;
    drop(writer);
    let _ = fs::remove_file(dst);
    fs::rename(&tmp, dst)
        .map_err(|e| format!("Failed to move {} into place: {e}", dst.display()))?;
    Ok(bytes)
}

fn is_valid_vad_file(path: &Path) -> bool {
    fs::metadata(path).map(|m| m.len() >= 100_000).unwrap_or(false)
}

fn is_valid_tzf_file(path: &Path) -> bool {
    let Ok(meta) = fs::metadata(path) else {
        return false;
    };
    if meta.len() < 1_000_000 {
        return false;
    }
    let Ok(mut f) = File::open(path) else {
        return false;
    };
    let mut magic = [0u8; 3];
    f.read_exact(&mut magic).is_ok() && &magic == b"TZF"
}

fn download_and_extract(
    models_dir: &Path,
    model_id: &str,
    progress_cb: &dyn Fn(u32, &str, u64, u64),
) -> Result<(PathBuf, PathBuf), String> {
    if !is_valid_model_id(model_id) {
        return Err(format!("Invalid model id: {model_id}"));
    }
    fs::create_dir_all(models_dir)
        .map_err(|e| format!("Cannot create models directory {}: {e}", models_dir.display()))?;

    let (asr_path, vad_path) = model_paths(models_dir, model_id);

    // 1. Download Silero VAD if missing or corrupt (~1.9 MiB gzipped)
    if !is_valid_vad_file(&vad_path) {
        let _ = fs::remove_file(&vad_path);
        let vad_gz = models_dir.join(VAD_GZ);
        let hf_url = format!("{HF_BASE_URL}/{VAD_GZ}");
        let gh_url = format!("{GH_BASE_URL}/{VAD_GZ}");
        if let Err(e1) = download_file_with_progress(&hf_url, &vad_gz, VAD_GZ, 0, 8, 1_936_861, progress_cb) {
            eprintln!("HuggingFace VAD failed ({e1}), trying GitHub fallback...");
            download_file_with_progress(&gh_url, &vad_gz, VAD_GZ, 0, 8, 1_936_861, progress_cb)?;
        }
        progress_cb(9, "Extracting VAD...", 0, 0);
        gunzip_file(&vad_gz, &vad_path)?;
        let _ = fs::remove_file(&vad_gz);
    }

    // 2. Download ASR model if missing or corrupt (~30-39 MiB gzipped)
    if !is_valid_tzf_file(&asr_path) {
        let _ = fs::remove_file(&asr_path);
        let asr_gz_name = format!("{model_id}.tzf.gz");
        let asr_gz = models_dir.join(&asr_gz_name);
        let hf_url = format!("{HF_BASE_URL}/{asr_gz_name}");
        let gh_url = format!("{GH_BASE_URL}/{asr_gz_name}");
        if let Err(e1) = download_file_with_progress(&hf_url, &asr_gz, &asr_gz_name, 10, 80, 33_400_935, progress_cb) {
            eprintln!("HuggingFace model failed ({e1}), trying GitHub fallback...");
            download_file_with_progress(&gh_url, &asr_gz, &asr_gz_name, 10, 80, 33_400_935, progress_cb)?;
        }
        progress_cb(92, "Extracting model...", 0, 0);
        gunzip_file(&asr_gz, &asr_path)?;
        let _ = fs::remove_file(&asr_gz);
    }

    progress_cb(100, "Model ready", 0, 0);
    Ok((asr_path, vad_path))
}

fn load_models_from_disk(
    models_dir: &Path,
    model_id: &str,
    threads: u32,
) -> Result<(Models, Vec<String>), String> {
    let (asr_path, vad_path) = model_paths(models_dir, model_id);
    if !asr_path.exists() || !vad_path.exists() {
        return Err(format!("Model files missing for {model_id}"));
    }
    let mut models = Models::load_file(&asr_path, &vad_path)
        .map_err(|e| format!("Failed to load tinyasr model: {e}"))?;
    let t = if threads == 0 { 4 } else { threads.min(16) };
    models.set_threads(t as usize);
    let langs: Vec<String> = models.langs().into_iter().map(|s| s.to_string()).collect();
    Ok((models, langs))
}

fn emit_download_progress(pct: u32, label: &str, done: u64, total: u64) {
    emit(&format!(
        "{{\"type\":\"download_progress\",\"percent\":{pct},\"label\":{},\"done\":{done},\"total\":{total}}}",
        json_str(label)
    ));
}

fn read_wav_16k_mono(path: &Path) -> Result<Vec<f32>, String> {
    let data = fs::read(path).map_err(|e| format!("Cannot read WAV {}: {e}", path.display()))?;
    if data.len() < 44 || &data[0..4] != b"RIFF" || &data[8..12] != b"WAVE" {
        return Err("Not a valid RIFF/WAVE file".to_string());
    }
    let mut pos = 12;
    let mut audio_format = 0u16;
    let mut channels = 0u16;
    let mut sample_rate = 0u32;
    let mut bits_per_sample = 0u16;
    let mut pcm_bytes: Option<&[u8]> = None;

    while pos + 8 <= data.len() {
        let id = &data[pos..pos + 4];
        let size = u32::from_le_bytes(data[pos + 4..pos + 8].try_into().unwrap()) as usize;
        pos += 8;
        if pos + size > data.len() {
            break;
        }
        let body = &data[pos..pos + size];
        if id == b"fmt " && size >= 16 {
            audio_format = u16::from_le_bytes(body[0..2].try_into().unwrap());
            channels = u16::from_le_bytes(body[2..4].try_into().unwrap());
            sample_rate = u32::from_le_bytes(body[4..8].try_into().unwrap());
            bits_per_sample = u16::from_le_bytes(body[14..16].try_into().unwrap());
        } else if id == b"data" {
            pcm_bytes = Some(body);
        }
        pos += size + (size & 1);
    }

    let pcm = pcm_bytes.ok_or("WAV file has no data chunk")?;
    if channels == 0 || sample_rate == 0 {
        return Err("Invalid WAV format chunk".to_string());
    }

    let mut mono = Vec::new();
    match (audio_format, bits_per_sample) {
        (1, 16) => {
            let step = channels as usize * 2;
            for frame in pcm.chunks_exact(step) {
                let mut sum = 0.0f32;
                for c in 0..channels as usize {
                    let s = i16::from_le_bytes([frame[c * 2], frame[c * 2 + 1]]) as f32 / 32768.0;
                    sum += s;
                }
                mono.push(sum / channels as f32);
            }
        }
        (3, 32) => {
            let step = channels as usize * 4;
            for frame in pcm.chunks_exact(step) {
                let mut sum = 0.0f32;
                for c in 0..channels as usize {
                    let s = f32::from_le_bytes(frame[c * 4..c * 4 + 4].try_into().unwrap());
                    sum += s;
                }
                mono.push(sum / channels as f32);
            }
        }
        _ => {
            return Err(format!(
                "Unsupported WAV format (format={audio_format}, bits={bits_per_sample}); use PCM16 or IEEE float32"
            ));
        }
    }

    // Simple linear resampling if not 16 kHz.
    if sample_rate != 16_000 {
        let ratio = sample_rate as f64 / 16_000.0;
        let out_len = (mono.len() as f64 / ratio) as usize;
        let mut resampled = Vec::with_capacity(out_len);
        for i in 0..out_len {
            let p = i as f64 * ratio;
            let idx = p.floor() as usize;
            let frac = (p - idx as f64) as f32;
            let a = mono.get(idx).copied().unwrap_or(0.0);
            let b = mono.get(idx + 1).copied().unwrap_or(a);
            resampled.push(a + (b - a) * frac);
        }
        Ok(resampled)
    } else {
        Ok(mono)
    }
}

enum Cmd {
    Download {
        model_id: String,
    },
    Load {
        model_id: String,
        threads: u32,
        auto_download: bool,
    },
    Start {
        lang: String,
        beam: usize,
        low_cpu: bool,
        device_id: u32,
    },
    SwitchDevice {
        device_id: u32,
    },
    Stop,
    Cancel,
    Devices,
    Ping,
    Quit,
}

fn parse_cmd(line: &str) -> Option<Cmd> {
    let trimmed = line.trim();
    if trimmed.is_empty() {
        return None;
    }
    let parts: Vec<&str> = trimmed.split_whitespace().collect();
    match parts[0].to_ascii_uppercase().as_str() {
        "DOWNLOAD" => Some(Cmd::Download {
            model_id: parts.get(1).copied().unwrap_or(DEFAULT_MODEL).to_string(),
        }),
        "LOAD" => {
            let model_id = parts.get(1).copied().unwrap_or(DEFAULT_MODEL).to_string();
            let threads = parts
                .get(2)
                .and_then(|s| s.parse::<u32>().ok())
                .unwrap_or(4);
            let auto_download = parts
                .get(3)
                .map(|s| *s == "1" || s.eq_ignore_ascii_case("true"))
                .unwrap_or(true);
            Some(Cmd::Load {
                model_id,
                threads,
                auto_download,
            })
        }
        "START" => {
            let lang = parts.get(1).copied().unwrap_or("en").to_string();
            let beam = parts
                .get(2)
                .and_then(|s| s.parse::<usize>().ok())
                .unwrap_or(4);
            let low_cpu = parts
                .get(3)
                .map(|s| *s == "1" || s.eq_ignore_ascii_case("true"))
                .unwrap_or(false);
            let device_id = parts
                .get(4)
                .and_then(|s| {
                    if *s == "-1" || s.eq_ignore_ascii_case("default") {
                        Some(audio::WAVE_MAPPER)
                    } else {
                        s.parse::<u32>().ok()
                    }
                })
                .unwrap_or(audio::WAVE_MAPPER);
            Some(Cmd::Start {
                lang,
                beam,
                low_cpu,
                device_id,
            })
        }
        "SWITCH_DEVICE" => {
            let device_id = parts
                .get(1)
                .and_then(|s| {
                    if *s == "-1" || s.eq_ignore_ascii_case("default") {
                        Some(audio::WAVE_MAPPER)
                    } else {
                        s.parse::<u32>().ok()
                    }
                })
                .unwrap_or(audio::WAVE_MAPPER);
            Some(Cmd::SwitchDevice { device_id })
        }
        "STOP" => Some(Cmd::Stop),
        "CANCEL" => Some(Cmd::Cancel),
        "DEVICES" => Some(Cmd::Devices),
        "PING" => Some(Cmd::Ping),
        "QUIT" | "EXIT" => Some(Cmd::Quit),
        _ => None,
    }
}

fn spawn_stdin_reader(tx: Sender<Cmd>) {
    thread::Builder::new()
        .name("tinyasr-stdin".to_string())
        .spawn(move || {
            let stdin = io::stdin();
            let mut line = String::new();
            loop {
                line.clear();
                match stdin.read_line(&mut line) {
                    Ok(0) => {
                        // Parent closed stdin -> exit cleanly to avoid orphan process.
                        let _ = tx.send(Cmd::Quit);
                        break;
                    }
                    Ok(_) => {
                        if let Some(cmd) = parse_cmd(&line) {
                            let is_quit = matches!(cmd, Cmd::Quit);
                            if tx.send(cmd).is_err() || is_quit {
                                break;
                            }
                        }
                    }
                    Err(_) => {
                        let _ = tx.send(Cmd::Quit);
                        break;
                    }
                }
            }
        })
        .expect("Failed to spawn stdin reader thread");
}

struct ActiveSession {
    mic: audio::MicCapture,
    audio_rx: Receiver<audio::AudioFrame>,
    session: Session<'static>,
    last_level_emit: Instant,
}

fn serve_loop(models_dir: &Path) {
    let (cmd_tx, cmd_rx) = mpsc::channel::<Cmd>();
    spawn_stdin_reader(cmd_tx);

    let mut loaded_model_id: Option<String> = None;
    let mut loaded_models: Option<&'static Models> = None;
    let mut loaded_langs: Vec<String> = Vec::new();
    let mut active: Option<ActiveSession> = None;

    emit(&format!(
        "{{\"type\":\"ready\",\"version\":{},\"models_dir\":{}}}",
        tinyasr::version(),
        json_str(&models_dir.to_string_lossy())
    ));

    let stop_active = |active: &mut Option<ActiveSession>, finalize: bool| {
        if let Some(mut act) = active.take() {
            act.mic.stop();
            if finalize {
                // Flush remaining captured frames
                while let Ok(frame) = act.audio_rx.try_recv() {
                    let ev = act.session.push(&frame.samples);
                    if !ev.is_empty() {
                        emit(&format!("{{\"type\":\"events\",\"events\":{}}}", events_json(&ev)));
                    }
                }
                let ev = act.session.finish();
                if !ev.is_empty() {
                    emit(&format!("{{\"type\":\"events\",\"events\":{}}}", events_json(&ev)));
                }
                emit("{\"type\":\"stopped\"}");
            } else {
                emit("{\"type\":\"cancelled\"}");
            }
        }
    };

    let handle_cmd = |cmd: Cmd,
                      active: &mut Option<ActiveSession>,
                      loaded_model_id: &mut Option<String>,
                      loaded_models: &mut Option<&'static Models>,
                      loaded_langs: &mut Vec<String>|
     -> bool {
        match cmd {
            Cmd::Quit => {
                stop_active(active, false);
                emit_status("shutdown", "Exiting");
                return false;
            }
            Cmd::Ping => {
                emit("{\"type\":\"pong\"}");
            }
            Cmd::Devices => {
                let devs = audio::list_input_devices();
                let mut o = String::from("{\"type\":\"devices\",\"devices\":[");
                for (i, d) in devs.iter().enumerate() {
                    if i > 0 {
                        o.push(',');
                    }
                    json_esc(d, &mut o);
                }
                o.push_str("]}");
                emit(&o);
            }
            Cmd::Download { model_id } => {
                stop_active(active, false);
                emit_status("downloading", &model_id);
                match download_and_extract(models_dir, &model_id, &emit_download_progress) {
                    Ok((asr, _vad)) => {
                        emit(&format!(
                            "{{\"type\":\"downloaded\",\"model\":{},\"path\":{}}}",
                            json_str(&model_id),
                            json_str(&asr.to_string_lossy())
                        ));
                    }
                    Err(e) => {
                        emit_error(&e);
                        emit_status("error", &e);
                    }
                }
            }
            Cmd::Load {
                model_id,
                threads,
                auto_download,
            } => {
                stop_active(active, false);
                if loaded_model_id.as_deref() == Some(model_id.as_str()) && loaded_models.is_some()
                {
                    let mut langs_json = String::from("[");
                    for (i, l) in loaded_langs.iter().enumerate() {
                        if i > 0 {
                            langs_json.push(',');
                        }
                        json_esc(l, &mut langs_json);
                    }
                    langs_json.push(']');
                    emit(&format!(
                        "{{\"type\":\"loaded\",\"model\":{},\"langs\":{langs_json}}}",
                        json_str(&model_id)
                    ));
                    return true;
                }

                let (asr_path, vad_path) = model_paths(models_dir, &model_id);
                let mut downloaded_now = false;
                if !is_valid_tzf_file(&asr_path) || !is_valid_vad_file(&vad_path) {
                    if auto_download {
                        emit_status("downloading", &model_id);
                        if let Err(e) =
                            download_and_extract(models_dir, &model_id, &emit_download_progress)
                        {
                            emit_error(&e);
                            emit_status("error", &e);
                            return true;
                        }
                        downloaded_now = true;
                    } else {
                        emit_error(&format!("Model {model_id} is not downloaded yet"));
                        return true;
                    }
                }

                emit_status("loading", &model_id);
                let t0 = Instant::now();
                let mut load_res = load_models_from_disk(models_dir, &model_id, threads);
                // If an existing local file was corrupted, auto-heal once by deleting and re-downloading.
                if load_res.is_err() && auto_download && !downloaded_now {
                    let _ = fs::remove_file(&asr_path);
                    let _ = fs::remove_file(&vad_path);
                    emit_status("downloading", &model_id);
                    if let Err(e) =
                        download_and_extract(models_dir, &model_id, &emit_download_progress)
                    {
                        emit_error(&e);
                        emit_status("error", &e);
                        return true;
                    }
                    emit_status("loading", &model_id);
                    load_res = load_models_from_disk(models_dir, &model_id, threads);
                }
                match load_res {
                    Ok((m, langs)) => {
                        // Replace previous leaked &'static Models cleanly.
                        if let Some(old) = loaded_models.take() {
                            unsafe {
                                drop(Box::from_raw(old as *const Models as *mut Models));
                            }
                        }
                        let leaked: &'static Models = Box::leak(Box::new(m));
                        *loaded_models = Some(leaked);
                        *loaded_model_id = Some(model_id.clone());
                        *loaded_langs = langs;
                        let ms = t0.elapsed().as_millis();
                        let mut langs_json = String::from("[");
                        for (i, l) in loaded_langs.iter().enumerate() {
                            if i > 0 {
                                langs_json.push(',');
                            }
                            json_esc(l, &mut langs_json);
                        }
                        langs_json.push(']');
                        emit(&format!(
                            "{{\"type\":\"loaded\",\"model\":{},\"load_ms\":{ms},\"langs\":{langs_json}}}",
                            json_str(&model_id)
                        ));
                    }
                    Err(e) => {
                        emit_error(&e);
                        emit_status("error", &e);
                    }
                }
            }
            Cmd::Start {
                lang,
                beam,
                low_cpu,
                device_id,
            } => {
                stop_active(active, false);
                let Some(models) = *loaded_models else {
                    emit_error("No model loaded. Send LOAD first.");
                    return true;
                };
                let mut opt = Options::default();
                if beam > 0 {
                    opt.beam = beam;
                }
                opt.low_cpu = low_cpu;
                let session = match Session::new(models, &lang, opt) {
                    Ok(s) => s,
                    Err(e) => {
                        emit_error(&e);
                        return true;
                    }
                };
                let (audio_tx, audio_rx) = mpsc::channel::<audio::AudioFrame>();
                let mic = match audio::MicCapture::start(device_id, audio_tx) {
                    Ok(m) => m,
                    Err(e) => {
                        emit_error(&e);
                        return true;
                    }
                };
                emit(&format!(
                    "{{\"type\":\"started\",\"lang\":{}}}",
                    json_str(session.lang())
                ));
                *active = Some(ActiveSession {
                    mic,
                    audio_rx,
                    session,
                    last_level_emit: Instant::now(),
                });
            }
            Cmd::SwitchDevice { device_id } => {
                if let Some(act) = active.as_mut() {
                    act.mic.stop();
                    // Drain any residual frames captured from the old mic before swapping.
                    while let Ok(frame) = act.audio_rx.try_recv() {
                        let ev = act.session.push(&frame.samples);
                        if !ev.is_empty() {
                            emit(&format!(
                                "{{\"type\":\"events\",\"events\":{}}}",
                                events_json(&ev)
                            ));
                        }
                    }
                    let (audio_tx, audio_rx) = mpsc::channel::<audio::AudioFrame>();
                    match audio::MicCapture::start(device_id, audio_tx) {
                        Ok(new_mic) => {
                            act.mic = new_mic;
                            act.audio_rx = audio_rx;
                            let reported: i64 = if device_id == audio::WAVE_MAPPER {
                                -1
                            } else {
                                device_id as i64
                            };
                            emit(&format!(
                                "{{\"type\":\"device_switched\",\"device_id\":{reported}}}"
                            ));
                        }
                        Err(e) => {
                            emit_error(&e);
                            stop_active(active, true);
                        }
                    }
                } else {
                    emit_error("No active dictation session to switch device");
                }
            }
            Cmd::Stop => {
                stop_active(active, true);
            }
            Cmd::Cancel => {
                stop_active(active, false);
            }
        }
        true
    };

    loop {
        if active.is_some() {
            // Drain any pending commands first for instant Stop/Cancel/Quit responsiveness.
            let mut keep_running = true;
            loop {
                match cmd_rx.try_recv() {
                    Ok(cmd) => {
                        if !handle_cmd(
                            cmd,
                            &mut active,
                            &mut loaded_model_id,
                            &mut loaded_models,
                            &mut loaded_langs,
                        ) {
                            keep_running = false;
                            break;
                        }
                    }
                    Err(TryRecvError::Empty) => break,
                    Err(TryRecvError::Disconnected) => {
                        keep_running = false;
                        break;
                    }
                }
            }
            if !keep_running {
                break;
            }
            let Some(act) = active.as_mut() else {
                continue;
            };
            match act.audio_rx.recv_timeout(Duration::from_millis(25)) {
                Ok(frame) => {
                    // Combine any immediately-queued frames only for level metering smoothness,
                    // push every frame through tinyasr for real-time updates.
                    let now = Instant::now();
                    if now.duration_since(act.last_level_emit) >= Duration::from_millis(16) {
                        act.last_level_emit = now;
                        let mut b_json = String::with_capacity(96);
                        b_json.push('[');
                        for (bi, &v) in frame.bands.iter().enumerate() {
                            if bi > 0 {
                                b_json.push(',');
                            }
                            b_json.push_str(&format!("{v:.3}"));
                        }
                        b_json.push(']');
                        emit(&format!(
                            "{{\"type\":\"level\",\"rms\":{:.4},\"peak\":{:.4},\"bands\":{b_json}}}",
                            frame.rms, frame.peak
                        ));
                    }
                    let ev = act.session.push(&frame.samples);
                    if !ev.is_empty() {
                        emit(&format!(
                            "{{\"type\":\"events\",\"events\":{}}}",
                            events_json(&ev)
                        ));
                    }
                }
                Err(mpsc::RecvTimeoutError::Timeout) => {}
                Err(mpsc::RecvTimeoutError::Disconnected) => {
                    emit_error("Microphone capture disconnected");
                    stop_active(&mut active, true);
                }
            }
        } else {
            match cmd_rx.recv() {
                Ok(cmd) => {
                    if !handle_cmd(
                        cmd,
                        &mut active,
                        &mut loaded_model_id,
                        &mut loaded_models,
                        &mut loaded_langs,
                    ) {
                        break;
                    }
                }
                Err(_) => break,
            }
        }
    }

    stop_active(&mut active, false);
    if let Some(old) = loaded_models.take() {
        unsafe {
            drop(Box::from_raw(old as *const Models as *mut Models));
        }
    }
}

fn main() {
    let args: Vec<String> = env::args().collect();
    let mut models_dir = default_models_dir();
    let mut model_id = DEFAULT_MODEL.to_string();
    let mut lang = "en".to_string();
    let mut wav_path: Option<PathBuf> = None;
    let mut download_only = false;
    let mut list_devices = false;
    let mut threads: u32 = 4;
    let mut beam: usize = 4;

    let mut i = 1;
    while i < args.len() {
        match args[i].as_str() {
            "--models-dir" if i + 1 < args.len() => {
                models_dir = PathBuf::from(&args[i + 1]);
                i += 1;
            }
            "--model" if i + 1 < args.len() => {
                model_id = args[i + 1].clone();
                i += 1;
            }
            "--lang" if i + 1 < args.len() => {
                lang = args[i + 1].clone();
                i += 1;
            }
            "--wav" if i + 1 < args.len() => {
                wav_path = Some(PathBuf::from(&args[i + 1]));
                i += 1;
            }
            "--threads" if i + 1 < args.len() => {
                threads = args[i + 1].parse().unwrap_or(4);
                i += 1;
            }
            "--beam" if i + 1 < args.len() => {
                beam = args[i + 1].parse().unwrap_or(4);
                i += 1;
            }
            "--download" => {
                download_only = true;
                if i + 1 < args.len() && !args[i + 1].starts_with("--") {
                    model_id = args[i + 1].clone();
                    i += 1;
                }
            }
            "--list-devices" => {
                list_devices = true;
            }
            "--serve" => {}
            _ => {}
        }
        i += 1;
    }

    if list_devices {
        let devs = audio::list_input_devices();
        for (idx, name) in devs.iter().enumerate() {
            println!("{idx}: {name}");
        }
        return;
    }

    if download_only {
        match download_and_extract(&models_dir, &model_id, &emit_download_progress) {
            Ok((asr, vad)) => {
                emit(&format!(
                    "{{\"type\":\"downloaded\",\"model\":{},\"asr\":{},\"vad\":{}}}",
                    json_str(&model_id),
                    json_str(&asr.to_string_lossy()),
                    json_str(&vad.to_string_lossy())
                ));
            }
            Err(e) => {
                emit_error(&e);
                std::process::exit(1);
            }
        }
        return;
    }

    if let Some(wav) = wav_path {
        let t_load = Instant::now();
        let (models, langs) = match load_models_from_disk(&models_dir, &model_id, threads) {
            Ok(v) => v,
            Err(e) => {
                eprintln!("Error loading model: {e}");
                std::process::exit(1);
            }
        };
        let load_ms = t_load.elapsed().as_millis();
        eprintln!("Loaded {model_id} in {load_ms} ms (langs: {})", langs.join(", "));

        let pcm = match read_wav_16k_mono(&wav) {
            Ok(p) => p,
            Err(e) => {
                eprintln!("Error reading WAV: {e}");
                std::process::exit(1);
            }
        };
        let dur_s = pcm.len() as f64 / 16_000.0;
        let mut opt = Options::default();
        if beam > 0 {
            opt.beam = beam;
        }
        let mut session = match Session::new(&models, &lang, opt) {
            Ok(s) => s,
            Err(e) => {
                eprintln!("Session error: {e}");
                std::process::exit(1);
            }
        };

        let t0 = Instant::now();
        let mut committed = String::new();
        for chunk in pcm.chunks(audio::FRAME_SAMPLES) {
            let ev = session.push(chunk);
            for e in &ev {
                if let Event::Commit(ws) = e {
                    for w in ws {
                        if !committed.is_empty() && !w.join {
                            committed.push(' ');
                        }
                        committed.push_str(&w.text);
                    }
                }
            }
        }
        let ev = session.finish();
        for e in &ev {
            if let Event::Commit(ws) = e {
                for w in ws {
                    if !committed.is_empty() && !w.join {
                        committed.push(' ');
                    }
                    committed.push_str(&w.text);
                }
            }
        }
        let elapsed = t0.elapsed().as_secs_f64();
        let rtf = if elapsed > 0.0 { dur_s / elapsed } else { 0.0 };
        println!("{committed}");
        eprintln!("Processed {dur_s:.2}s audio in {elapsed:.3}s ({rtf:.1}x realtime)");
        return;
    }

    serve_loop(&models_dir);
}
