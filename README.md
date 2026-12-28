# Windhawk Mods

A collection of custom [Windhawk](https://windhawk.net/) mods for Windows.

## Mods Index

| Mod | ID | Version | Target Process | Description | Source |
| --- | -- | ------- | -------------- | ----------- | ------ |
| Windows Dynamic Island | `dynamic-island` | `1.0.0` | `explorer.exe` | Minimal, sleek Dynamic Island overlay with Clock (Home), Music Player, Todo List, Daily Musts, Focus Timer, and Reminders. | [dynamic-island.wh.cpp](./dynamic-island.wh.cpp) |
| TinyASR Voice to Text | `tinyasr-voice` | `1.0.0` | `explorer.exe` | On-device real-time voice-to-text dictation powered by Telegram's `tinyasr` (~33.7 MiB local models), customizable shortcut (default `Win+Alt`), and animated Direct2D overlay. | [tinyasr-voice.wh.cpp](./tinyasr-voice.wh.cpp) |

## Installation

1. Open Windhawk and click **Create a new mod**.
2. Replace the template code with the contents of the desired `.wh.cpp` file from this repository.
3. Click **Compile Mod** and enable it.
