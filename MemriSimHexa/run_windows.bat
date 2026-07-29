@echo off
setlocal

if "%~1"=="" (
  echo Usage: run_windows.bat ^<input-dir^>
  echo Example: run_windows.bat example\HfO2\resetV2.4
  exit /b 1
)

set INPUT_DIR=%~1
if not exist "%INPUT_DIR%" (
  echo Input directory "%INPUT_DIR%" does not exist.
  exit /b 1
)

set EXE="%~dp0build\Release\MemriSimHexa.exe"
if not exist %EXE% (
  set EXE="%~dp0build\MemriSimHexa.exe"
)
if not exist %EXE% (
  echo Executable not found. Run build_windows.bat first.
  exit /b 1
)

pushd "%INPUT_DIR%"
%EXE%
popd
endlocal
