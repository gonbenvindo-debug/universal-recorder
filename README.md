# Universal Recorder

A 17 KiB screen recorder for Windows 10 (version 2004 or later) and Windows 11 x64. Written in x64 assembly, it records a monitor to MP4 with H.264 video and mixes system sound and microphone input into a stereo AAC track. Capture and encoding use the Windows APIs.

## Usage

[Download Universal-Recorder-x64.exe](https://github.com/gonbenvindo-debug/universal-recorder/releases/latest/download/Universal-Recorder-x64.exe) and run it. Press **Ctrl+Shift+R** to start a recording and press it again to save it. The notification icon is yellow when idle and red while recording. Recordings go to your Videos folder by default.

Click the icon to choose the monitor, video resolution, frame rate, output folder or global shortcut. The automatic monitor setting follows the pointer at the start of recording. If one audio source is available, the recorder uses it. With both sources unavailable it saves video only.

Version 2 stores its preferences in `%LOCALAPPDATA%\UniversalRecorderAsm.ini` and starts with its defaults when upgrading from 1.x.

## Build

Install the Visual Studio Build Tools with the x64 C++ tools (including MASM) and the Windows SDK. Run the following in the source directory on Windows x64.

```bat
build.cmd
```

The output is `UniversalRecorder.exe`. Run `build.cmd test` to build it and check stereo mixing, monitor information and x64 unwind metadata.

The 1.x implementation was based on [wcap by Martins Mozeiko](https://github.com/mmozeiko/wcap/tree/aa25ccb806d7a6e1c0bfdcca863aabcd8e9badfa). [License](LICENSE)
