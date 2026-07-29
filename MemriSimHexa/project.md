# MemriSimHexa

## What it is
MemriSimHexa is a C++ kinetic Monte Carlo simulator for resistive switching devices and filament formation. It reads input configuration from an `IN` file and parameter values from `PARA`, then runs voltage/current time evolution and exports simulation outputs.

## Key files and folders
- `src/` - source code for simulation, model, I/O, and utilities
- `build/` - compiled executable and build artifacts
- `example/` - sample input cases
- `example/HfO2/resetV2.4` - sample case used for testing

## How it runs
1. Build with CMake and a supported compiler (MinGW or MSVC). Example:
   ```powershell
   cd MemriSimHexa
   mkdir build
   cd build
   cmake -G "MinGW Makefiles" ..
   cmake --build .
   ```
2. Run the executable from an example folder containing `IN` and `PARA`:
   ```powershell
   cd ..\example\HfO2\resetV2.4
   ..\..\build\MemriSimHexa.exe
   ```
3. Output files are written in the current folder if enabled in `IN`:
   - `pos0.dat` (structure snapshots)
   - `IV0.dat` (time/volt/current trace)
   - `final` (final structure data if `WRITE` is enabled)

## Notes
- The simulator reads `IN` and expects `PARA` and optionally `final` if `READ=1`.
- Build and run should be done from the folder containing the input files to ensure correct I/O.
- The executable prints progress to the console and appends output data to files.
