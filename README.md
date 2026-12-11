# Universal Recorder

A screen recorder for Windows 10 version 2004 or later and Windows 11 x64. It saves H.264 video and stereo AAC audio to MP4, mixing system sound with microphone input. The recorder is implemented in x64 assembly. Three Direct3D compute shaders resize the video and convert its colours.

[Download Universal-Recorder-x64.exe](https://github.com/gonbenvindo-debug/universal-recorder/releases/latest/download/Universal-Recorder-x64.exe) and run it. A yellow dot appears next to the clock. Press **Ctrl+Shift+R** to start recording and press it again to stop. The dot turns red while recording.

Right-click the dot for the recording commands, supported frame rates and resolutions, recordings folder, keyboard shortcut and exit command. With multiple monitors, the menu also lets you select a display or follow the pointer. While recording, the menu shows the elapsed time. The folder picker and shortcut editor open only when selected.

Version 2.1 reads the original preferences from `%LOCALAPPDATA%\Universal Recorder.ini`. Version 2.0 used a separate file.

## Build

Install LLVM for Windows (Clang), Visual Studio Build Tools with the x64 C++ tools, and Windows SDK 10.0.26100 or later. Run `build.cmd` from the source directory to assemble and link `UniversalRecorder.exe`. Run `build.cmd test` to check monitor selection and microphone mixing against the same assembly object.

The x64 assembly was derived from the [original recorder](https://github.com/gonbenvindo-debug/universal-recorder/tree/db5c15bdf4431442fd50e4143ee01cb907d0fa8d) using LLVM. Based on [wcap by Martins Mozeiko](https://github.com/mmozeiko/wcap/tree/aa25ccb806d7a6e1c0bfdcca863aabcd8e9badfa). [License](LICENSE)
