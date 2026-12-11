@echo off
setlocal
pushd "%~dp0" || exit /b 1
where /q cl.exe
if errorlevel 1 (
  for /f "usebackq tokens=*" %%V in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do call "%%V\Common7\Tools\VsDevCmd.bat" -arch=x64 -host_arch=x64 -no_logo || goto failed
)
where /q clang.exe || set "PATH=%ProgramFiles%\LLVM\bin;%PATH%"
if not exist build mkdir build || goto failed
for %%S in (ResizePassH ResizePassV ConvertSinglePass) do (
  fxc /nologo /WX /Ges /O3 /Qstrip_reflect /Qstrip_debug /Qstrip_priv /T cs_5_0 /E %%S /Fo build\%%S.dxbc shaders.hlsl >nul || goto failed
  fxc /nologo /compress /Fo build\%%S.dcs build\%%S.dxbc >nul || goto failed
)
rc /nologo /fo build\recorder.res recorder.rc || goto failed
clang --target=x86_64-pc-windows-msvc -c recorder.s -o build\recorder.obj || goto failed
set "libs=kernel32.lib user32.lib gdi32.lib shell32.lib shlwapi.lib comctl32.lib ole32.lib ntdll.lib dxgi.lib d3dcompiler.lib d3d11.lib dwmapi.lib evr.lib mfplat.lib mfuuid.lib mfreadwrite.lib wmcodecdspuuid.lib dmoguids.lib ksuser.lib strmiids.lib uuid.lib avrt.lib OneCore.lib CoreMessaging.lib"
link /nologo /nodefaultlib /subsystem:windows /entry:UniversalRecorderEntry /machine:x64 /Brepro /INCREMENTAL:NO /NOCOFFGRPINFO /EMITTOOLVERSIONINFO:NO /OPT:REF,ICF /MERGE:.pdata=.rdata /dynamicbase /highentropyva /nxcompat /export:NvOptimusEnablement,DATA /implib:build\recorder.lib /manifest:embed /manifestinput:recorder.manifest /out:UniversalRecorder.exe build\recorder.obj build\recorder.res %libs% ucrt.lib libvcruntime.lib libcmt.lib || goto failed
if /i "%~1"=="test" (
  cl /nologo /std:c11 /O1 /MT /Fo:build\check.obj tests\check.c build\recorder.obj /Fe:build\check.exe /link %libs% || goto failed
  build\check.exe || goto failed
  echo Checks passed.
)
popd
exit /b 0
:failed
popd
exit /b 1
