# Universal Recorder

A 16.5 KiB screen recorder for Windows 10 (version 2004 or later) and Windows 11 x64. Written in x64 assembly, it records a monitor to MP4 with H.264 video and mixes system sound and microphone input into a stereo AAC track. Capture and encoding use the Windows APIs.

## Usage

[Download Universal-Recorder-x64.exe](https://github.com/gonbenvindo-debug/universal-recorder/releases/latest/download/Universal-Recorder-x64.exe) and run it. Press **Ctrl+Shift+R** to start a recording and press it again to save it. The notification icon is yellow when idle and red while recording. Recordings go to your Videos folder by default.

Right-click the icon next to the clock to start or stop recording and to choose the monitor, resolution, frame rate, recordings folder or global shortcut. The folder picker and shortcut editor open only when selected. The automatic monitor setting follows the pointer at the start of recording. Choose **Native** for the monitor’s own resolution or a preset such as **720p** or **1080p**. Presets keep the monitor’s aspect ratio and never upscale. If one audio source is available, the recorder uses it. With both sources unavailable it saves video only.

This version uses the preferences from 2.0 in `%LOCALAPPDATA%\UniversalRecorderAsm.ini`. Versions 1.x and 2.1 used a separate file.

## Build

Install the Visual Studio Build Tools with the x64 C++ tools (including MASM) and the Windows SDK. Run the following in the source directory on Windows x64.

```bat
build.cmd
```

The output is `UniversalRecorder.exe`. Run `build.cmd test` to build it and check stereo mixing, monitor information and x64 unwind metadata.

The 1.x implementation was based on [wcap by Martins Mozeiko](https://github.com/mmozeiko/wcap/tree/aa25ccb806d7a6e1c0bfdcca863aabcd8e9badfa). [License](LICENSE)
