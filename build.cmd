@echo off
setlocal
pushd "%~dp0" || exit /b 1
where /q ml64.exe
if errorlevel 1 (
  for /f "usebackq tokens=*" %%V in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do call "%%V\Common7\Tools\VsDevCmd.bat" -arch=x64 -host_arch=x64 -no_logo
)
if not exist build mkdir build || goto failed
set "libs=kernel32.lib user32.lib gdi32.lib shell32.lib shlwapi.lib comctl32.lib ole32.lib mfplat.lib mfreadwrite.lib mfuuid.lib"
set "flags=/nologo /nodefaultlib /machine:x64 /Brepro /NOCOFFGRPINFO /EMITTOOLVERSIONINFO:NO /OPT:REF,ICF /MERGE:.pdata=.rdata /dynamicbase /highentropyva /nxcompat"
rc /nologo /fo build\recorder.res recorder.rc || goto failed
ml64 /nologo /c /Fo build\recorder.obj recorder.asm || goto failed
link %flags% /subsystem:windows /entry:entry /out:UniversalRecorder.exe build\recorder.obj build\recorder.res %libs% || goto failed
if /i not "%~1"=="test" goto done
ml64 /nologo /c /Fo build\check.obj tests\check.asm || goto failed
link %flags% /subsystem:console /entry:check /out:build\check.exe build\check.obj build\recorder.obj %libs% || goto failed
build\check.exe || goto failed
echo Checks passed.
:done
popd
exit /b 0
:failed
popd
exit /b 1
