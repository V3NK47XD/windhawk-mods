//! Zero-dependency Windows WinMM (`waveIn`) 16 kHz mono PCM16 microphone capture.
//! Uses `CALLBACK_EVENT` with a dedicated capture thread for lock-free, glitch-free
//! 40 ms audio frames (640 samples) matching `tinyasr`'s native frame size.

use std::ffi::c_void;
use std::ptr;
use std::sync::atomic::{AtomicBool, Ordering};
use std::sync::mpsc::Sender;
use std::sync::Arc;
use std::thread::{self, JoinHandle};

pub const SAMPLE_RATE: u32 = 16_000;
pub const FRAME_SAMPLES: usize = 640; // 40 ms at 16 kHz
const NUM_BUFFERS: usize = 10; // 400 ms ring buffer

pub const WAVE_MAPPER: u32 = u32::MAX;
const WAVE_FORMAT_PCM: u16 = 1;
const CALLBACK_EVENT: u32 = 0x0005_0000;
const MMSYSERR_NOERROR: u32 = 0;
const WHDR_DONE: u32 = 0x0000_0001;
const WAIT_OBJECT_0: u32 = 0;
const INFINITE: u32 = 0xFFFF_FFFF;

type HWAVEIN = *mut c_void;
type HANDLE = *mut c_void;

#[repr(C)]
#[derive(Clone, Copy)]
struct WAVEFORMATEX {
    w_format_tag: u16,
    n_channels: u16,
    n_samples_per_sec: u32,
    n_avg_bytes_per_sec: u32,
    n_block_align: u16,
    w_bits_per_sample: u16,
    cb_size: u16,
}

#[repr(C)]
struct WAVEHDR {
    lp_data: *mut u8,
    dw_buffer_length: u32,
    dw_bytes_recorded: u32,
    dw_user: usize,
    dw_flags: u32,
    dw_loops: u32,
    lp_next: *mut WAVEHDR,
    reserved: usize,
}

#[repr(C)]
struct WAVEINCAPSW {
    w_mid: u16,
    w_pid: u16,
    v_driver_version: u32,
    sz_pname: [u16; 32],
    dw_formats: u32,
    w_channels: u16,
    w_reserved1: u16,
}

#[link(name = "winmm")]
unsafe extern "system" {
    fn waveInGetNumDevs() -> u32;
    fn waveInGetDevCapsW(device_id: usize, pwic: *mut WAVEINCAPSW, cbwic: u32) -> u32;
    fn waveInOpen(
        phwi: *mut HWAVEIN,
        u_device_id: u32,
        pwfx: *const WAVEFORMATEX,
        dw_callback: usize,
        dw_instance: usize,
        fdw_open: u32,
    ) -> u32;
    fn waveInPrepareHeader(hwi: HWAVEIN, pwh: *mut WAVEHDR, cbwh: u32) -> u32;
    fn waveInUnprepareHeader(hwi: HWAVEIN, pwh: *mut WAVEHDR, cbwh: u32) -> u32;
    fn waveInAddBuffer(hwi: HWAVEIN, pwh: *mut WAVEHDR, cbwh: u32) -> u32;
    fn waveInStart(hwi: HWAVEIN) -> u32;
    fn waveInStop(hwi: HWAVEIN) -> u32;
    fn waveInReset(hwi: HWAVEIN) -> u32;
    fn waveInClose(hwi: HWAVEIN) -> u32;
}

#[link(name = "kernel32")]
unsafe extern "system" {
    fn CreateEventW(
        lp_event_attributes: *mut c_void,
        b_manual_reset: i32,
        b_initial_state: i32,
        lp_name: *const u16,
    ) -> HANDLE;
    fn SetEvent(h_event: HANDLE) -> i32;
    fn WaitForSingleObject(h_handle: HANDLE, dw_milliseconds: u32) -> u32;
    fn CloseHandle(h_object: HANDLE) -> i32;
}

#[derive(Clone, Debug)]
pub struct AudioFrame {
    pub samples: Vec<f32>,
    pub rms: f32,
    pub peak: f32,
}

/// Wrapper so we can signal the capture event on stop without violating Send/Sync rules.
#[derive(Clone, Copy)]
struct EventHandle(usize);

impl EventHandle {
    fn signal(self) {
        if self.0 != 0 {
            unsafe {
                SetEvent(self.0 as HANDLE);
            }
        }
    }
}

pub fn list_input_devices() -> Vec<String> {
    let count = unsafe { waveInGetNumDevs() };
    let mut names = Vec::with_capacity(count as usize);
    for i in 0..count {
        let mut caps = unsafe { std::mem::zeroed::<WAVEINCAPSW>() };
        let rc = unsafe {
            waveInGetDevCapsW(
                i as usize,
                &mut caps,
                std::mem::size_of::<WAVEINCAPSW>() as u32,
            )
        };
        if rc == MMSYSERR_NOERROR {
            let end = caps
                .sz_pname
                .iter()
                .position(|&c| c == 0)
                .unwrap_or(caps.sz_pname.len());
            names.push(String::from_utf16_lossy(&caps.sz_pname[..end]));
        } else {
            names.push(format!("Microphone {i}"));
        }
    }
    names
}

pub struct MicCapture {
    stop_flag: Arc<AtomicBool>,
    event: EventHandle,
    thread: Option<JoinHandle<()>>,
}

impl MicCapture {
    pub fn start(device_id: u32, tx: Sender<AudioFrame>) -> Result<Self, String> {
        let num_devs = unsafe { waveInGetNumDevs() };
        if num_devs == 0 {
            return Err("No microphone input device found".to_string());
        }
        let chosen_dev = if device_id != WAVE_MAPPER && device_id < num_devs {
            device_id
        } else {
            WAVE_MAPPER
        };

        let event = unsafe { CreateEventW(ptr::null_mut(), 0, 0, ptr::null()) };
        if event.is_null() {
            return Err("Failed to create audio capture event".to_string());
        }

        let fmt = WAVEFORMATEX {
            w_format_tag: WAVE_FORMAT_PCM,
            n_channels: 1,
            n_samples_per_sec: SAMPLE_RATE,
            n_avg_bytes_per_sec: SAMPLE_RATE * 2,
            n_block_align: 2,
            w_bits_per_sample: 16,
            cb_size: 0,
        };

        let mut hwi: HWAVEIN = ptr::null_mut();
        let rc = unsafe {
            waveInOpen(
                &mut hwi,
                chosen_dev,
                &fmt,
                event as usize,
                0,
                CALLBACK_EVENT,
            )
        };
        if rc != MMSYSERR_NOERROR || hwi.is_null() {
            unsafe { CloseHandle(event) };
            return Err(format!("Failed to open microphone (WinMM error {rc})"));
        }

        let stop_flag = Arc::new(AtomicBool::new(false));
        let stop_clone = Arc::clone(&stop_flag);
        let hwi_val = hwi as usize;
        let event_val = event as usize;

        let thread = thread::Builder::new()
            .name("tinyasr-mic".to_string())
            .spawn(move || {
                capture_loop(hwi_val as HWAVEIN, event_val as HANDLE, stop_clone, tx);
            })
            .map_err(|e| {
                unsafe {
                    waveInClose(hwi);
                    CloseHandle(event);
                }
                format!("Failed to spawn microphone thread: {e}")
            })?;

        Ok(Self {
            stop_flag,
            event: EventHandle(event_val),
            thread: Some(thread),
        })
    }

    pub fn stop(&mut self) {
        self.stop_flag.store(true, Ordering::Release);
        self.event.signal();
        if let Some(t) = self.thread.take() {
            let _ = t.join();
        }
    }
}

impl Drop for MicCapture {
    fn drop(&mut self) {
        self.stop();
    }
}

fn capture_loop(hwi: HWAVEIN, event: HANDLE, stop_flag: Arc<AtomicBool>, tx: Sender<AudioFrame>) {
    let bytes_per_buf = FRAME_SAMPLES * 2;
    let mut bufs: Vec<Box<[u8]>> = (0..NUM_BUFFERS)
        .map(|_| vec![0u8; bytes_per_buf].into_boxed_slice())
        .collect();
    let mut hdrs: Vec<Box<WAVEHDR>> = bufs
        .iter_mut()
        .map(|b| {
            Box::new(WAVEHDR {
                lp_data: b.as_mut_ptr(),
                dw_buffer_length: bytes_per_buf as u32,
                dw_bytes_recorded: 0,
                dw_user: 0,
                dw_flags: 0,
                dw_loops: 0,
                lp_next: ptr::null_mut(),
                reserved: 0,
            })
        })
        .collect();

    let hdr_size = std::mem::size_of::<WAVEHDR>() as u32;
    let mut prepared = Vec::with_capacity(NUM_BUFFERS);
    for (i, hdr) in hdrs.iter_mut().enumerate() {
        let rc = unsafe { waveInPrepareHeader(hwi, hdr.as_mut(), hdr_size) };
        if rc == MMSYSERR_NOERROR {
            prepared.push(i);
            unsafe {
                waveInAddBuffer(hwi, hdr.as_mut(), hdr_size);
            }
        }
    }

    let _ = unsafe { waveInStart(hwi) };

    let emit_buffer = |hdr: &WAVEHDR| {
        let recorded = (hdr.dw_bytes_recorded as usize).min(bytes_per_buf);
        let n_samples = recorded / 2;
        if n_samples == 0 {
            return true;
        }
        let mut samples = Vec::with_capacity(n_samples);
        let mut sum_sq = 0.0f32;
        let mut peak = 0.0f32;
        for i in 0..n_samples {
            let lo = unsafe { *hdr.lp_data.add(i * 2) };
            let hi = unsafe { *hdr.lp_data.add(i * 2 + 1) };
            let s = i16::from_le_bytes([lo, hi]) as f32 / 32768.0;
            sum_sq += s * s;
            let a = s.abs();
            if a > peak {
                peak = a;
            }
            samples.push(s);
        }
        let rms = (sum_sq / n_samples as f32).sqrt();
        tx.send(AudioFrame { samples, rms, peak }).is_ok()
    };

    while !stop_flag.load(Ordering::Acquire) {
        let wr = unsafe { WaitForSingleObject(event, 100) };
        if wr != WAIT_OBJECT_0 && !stop_flag.load(Ordering::Acquire) {
            continue;
        }
        if stop_flag.load(Ordering::Acquire) {
            break;
        }
        for &i in &prepared {
            let flags = hdrs[i].dw_flags;
            if (flags & WHDR_DONE) != 0 {
                let keep_going = emit_buffer(&hdrs[i]);
                hdrs[i].dw_bytes_recorded = 0;
                if keep_going && !stop_flag.load(Ordering::Acquire) {
                    unsafe {
                        waveInAddBuffer(hwi, hdrs[i].as_mut(), hdr_size);
                    }
                } else {
                    stop_flag.store(true, Ordering::Release);
                    break;
                }
            }
        }
    }

    // Stop and reset so any partially-filled buffer completes and can be flushed cleanly.
    unsafe {
        waveInStop(hwi);
        waveInReset(hwi);
    }
    for &i in &prepared {
        if (hdrs[i].dw_flags & WHDR_DONE) != 0 && hdrs[i].dw_bytes_recorded > 0 {
            let _ = emit_buffer(&hdrs[i]);
            hdrs[i].dw_bytes_recorded = 0;
        }
    }
    for &i in &prepared {
        unsafe {
            waveInUnprepareHeader(hwi, hdrs[i].as_mut(), hdr_size);
        }
    }
    unsafe {
        waveInClose(hwi);
        CloseHandle(event);
    }
    let _ = INFINITE;
}
