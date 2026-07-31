# MemriSimHexa

## What it is
MemriSimHexa is a C++ kinetic Monte Carlo simulator for resistive switching devices and filament formation. It reads input configuration from an `IN` file and parameter values from `PARA`, then runs voltage/current time evolution and exports simulation outputs.

## Key files and folders
- `src/` - source code for simulation, model, I/O, and utilities
- `build/` - compiled executable and build artifacts
- `example/` - sample input cases (Al2O3, HfO2, TaOx, TaOx&HfO2, transient response)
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

## Quick plotting
A small Python helper is included to plot the I–V curve produced in `IV0.dat`.

- Script: `scripts/plot_iv.py` — plots `IV0.dat` (default path `example/HfO2/resetV2.4/IV0.dat`).
- Requirements: install with `pip install -r requirements.txt`.

Usage examples:
```powershell
pip install -r requirements.txt
# show plot (default example path)
python scripts/plot_iv.py
# plot a specific IV file and save PNG
python scripts/plot_iv.py path\to\IV0.dat --save iv_plot.png
```

Place the `IV0.dat` in the current working folder or pass its path to the script.

## Multilayer / heterostructure support

By default `PARA` describes one uniform oxide layer (single `K`, `p0`,
`E_b1`/`E_b2`/`E_b3` for the whole box). To model a real stack like
Ti/TaOx/HfO2/Pt as two distinct materials, add layer keys to `PARA`:

```
NUM_LAYERS      2
LAYER1_THICK    15      # thickness in unit cells, starting at z=0 (top electrode side)
LAYER1_K        10.3
LAYER1_p0       10.0
LAYER1_E_b1     1.3
LAYER1_E_b2     1.5
LAYER1_E_b3     0.5
LAYER2_THICK    15
LAYER2_K        25
LAYER2_p0       7.92
LAYER2_E_b1     1.6
LAYER2_E_b2     1.7
LAYER2_E_b3     0.5
```

`LAYER1_THICK`+`LAYER2_THICK`+... must sum to `BOX_Z`, or the run aborts
with a `PARA FILE ERROR`. Layer 1 sits nearest `z=0` (top electrode side);
layer numbering follows the device stack top-to-bottom.

**Scope of this pass — energetics only.** Each layer's kMC barriers
(`E_b1`/`E_b2`/`E_b3`) and dielectric/dipole terms (`K`, `p0`, hence
`gamma`) now genuinely differ per material, so filament nucleation and
growth rate change as the filament crosses a layer boundary. The current
calculation (electron tunneling + Poole-Frenkel, and the electric field
solve) is **not** yet per-layer — it still uses the flat `K`/`p0`/`phi_sb1`/
`phi_sb2`/`N_c`/`miu`/`m_star` fields as a single effective approximation
for the whole stack, same as before. A worked example is in
`example/HfO2/multilayer_TaOx_HfO2/`.

When `NUM_LAYERS` is absent, behavior is unchanged from before this
feature existed (verified by regression-testing `example/HfO2/resetV2.4`).
