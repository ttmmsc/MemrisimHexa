@echo off
setlocal

rem Build MemriSimHexa using CMake and the default generator
set BUILD_DIR=%~dp0build
if not exist "%BUILD_DIR%" mkdir "%BUILD_DIR%"
cd /d "%BUILD_DIR%"
cmake ..
if errorlevel 1 (
  echo CMake configuration failed.
  exit /b 1
)
cmake --build . --config Release
if errorlevel 1 (
  echo Build failed.
  exit /b 1
)

echo Build completed successfully.
endlocal
