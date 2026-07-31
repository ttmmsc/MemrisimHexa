
# -*- coding: utf-8 -*-
"""
MemriSim IV Plotting Suite (Auto, full set)
-------------------------------------------
Reads "IV0.dat" and saves PNG figures. Keeps the three original-styled files
AND saves additional helpful plots.

Original-style outputs (kept as-is):
  - figures/I-V curve.png
  - figures/Memristor I-V_bipolar switching.png
  - figures/Current vs time_log scale.png

Additional outputs:
  - figures/voltage_vs_time.png
  - figures/current_vs_time.png
  - figures/voltage_current_vs_time.png
  - figures/iv_curve_linear.png     (line plot version)
  - figures/iv_curve_log.png        (log current)
  - figures/iv_curve_symlog.png     (bipolar, symlog current)

Run:
    python memrisim_iv_suite_auto.py
"""
import os
import numpy as np
import matplotlib.pyplot as plt

INFILE = "IV0.dat"
OUTDIR = "figures"
DPI = 300
LINTHRESH = 1e-9  # for symlog

def ensure_dir(d):
    os.makedirs(d, exist_ok=True)

def save_png(fig, outdir, filename, dpi=DPI):
    ensure_dir(outdir)
    path = os.path.join(outdir, filename)
    fig.tight_layout()
    fig.savefig(path, dpi=dpi, bbox_inches="tight")

def load_iv_data(path):
    data = np.loadtxt(path, skiprows=1)
    if data.shape[1] < 3:
        raise ValueError("Expected at least 3 columns: time, voltage, current.")
    t = data[:,0]; v = data[:,1]; i = data[:,2]
    return t, v, i

# --------- Original style figures ----------
def fig_iv_curve_original(v, i):
    f = plt.figure()
    ax = f.add_subplot(111)
    ax.plot(v, i, linestyle="none", marker="o", markersize=4, color="green")
    ax.set_xlabel("Voltage (V)")
    ax.set_ylabel("Current (A)")
    ax.set_title("I–V Curve")
    ax.grid(True)
    return f

def fig_bipolar_symlog_original(v, i):
    i_signed = i * np.sign(v)
    f = plt.figure()
    ax = f.add_subplot(111)
    ax.plot(v, i_signed, linestyle="-", linewidth=1.8)  # default blue
    ax.axhline(0, color="k", linewidth=1.0)
    ax.axvline(0, color="k", linewidth=1.0)
    ax.set_xlabel("Voltage (V)")
    ax.set_ylabel("Current (A)")
    ax.set_title("Memristor I–V (bipolar switching)")
    ax.grid(True, which="both", alpha=0.3)
    return f

def fig_current_time_log_original(t, i):
    f = plt.figure()
    ax = f.add_subplot(111)
    ax.plot(t, i, color="red", label="Current")
    ax.set_xlabel("Time")
    ax.set_ylabel("Current (A)")
    ax.set_title("Current vs Time (log scale)")
    ax.set_yscale("log")
    ax.grid(True, which="both")
    ax.legend()
    return f

# --------- Additional figures ----------
def figs_time_set(t, v, i):
    figs = {}
    f1 = plt.figure()
    ax = f1.add_subplot(111)
    ax.plot(t, v, label="Voltage")
    ax.set_xlabel("Time")
    ax.set_ylabel("Voltage (V)")
    ax.set_title("Voltage vs Time")
    ax.grid(True)
    ax.legend()
    figs["voltage_vs_time.png"] = f1

    f2 = plt.figure()
    ax = f2.add_subplot(111)
    ax.plot(t, i, label="Current")
    ax.set_xlabel("Time")
    ax.set_ylabel("Current (A)")
    ax.set_title("Current vs Time")
    ax.grid(True)
    ax.legend()
    figs["current_vs_time.png"] = f2

    f3 = plt.figure()
    ax = f3.add_subplot(111)
    ax.plot(t, v, label="Voltage")
    ax.plot(t, i, label="Current")
    ax.set_xlabel("Time")
    ax.set_ylabel("Value")
    ax.set_title("Voltage and Current vs Time")
    ax.grid(True)
    ax.legend()
    figs["voltage_current_vs_time.png"] = f3

    return figs

def figs_iv_set(v, i, linthresh=1e-9):
    figs = {}

    # Line plot version (for reports)
    f_lin = plt.figure()
    ax = f_lin.add_subplot(111)
    ax.plot(v, i, linewidth=1.8)
    ax.set_xlabel("Voltage (V)")
    ax.set_ylabel("Current (A)")
    ax.set_title("I–V Curve (line)")
    ax.grid(True)
    figs["iv_curve_linear.png"] = f_lin

    # Log current
    f_log = plt.figure()
    ax = f_log.add_subplot(111)
    ax.plot(v, i, linewidth=1.8)
    ax.set_xlabel("Voltage (V)")
    ax.set_ylabel("Current (A)")
    ax.set_title("I–V Curve (log current)")
    ax.set_yscale("log")
    ax.grid(True, which="both")
    figs["iv_curve_log.png"] = f_log

    # Symlog current (bipolar)
    i_signed = i * np.sign(v)
    f_sym = plt.figure()
    ax = f_sym.add_subplot(111)
    ax.plot(v, i_signed, linewidth=1.8)
    ax.axhline(0, color="k", linewidth=1.0)
    ax.axvline(0, color="k", linewidth=1.0)
    ax.set_xlabel("Voltage (V)")
    ax.set_ylabel("Current (A)")
    ax.set_title("I–V Curve (symlog current)")
    ax.set_yscale("symlog", linthresh=linthresh)
    ax.grid(True, which="both", alpha=0.3)
    figs["iv_curve_symlog.png"] = f_sym

    return figs

def main():
    t, v, i = load_iv_data(INFILE)

    # Original styles (exact filenames)
    f1 = fig_iv_curve_original(v, i)
    save_png(f1, OUTDIR, "I-V curve.png")

    f2 = fig_bipolar_symlog_original(v, i)
    save_png(f2, OUTDIR, "Memristor I-V_bipolar switching.png")

    f3 = fig_current_time_log_original(t, i)
    save_png(f3, OUTDIR, "Current vs time_log scale.png")

    # Additional time figures
    for fname, fig in figs_time_set(t, v, i).items():
        save_png(fig, OUTDIR, fname)

    # Additional IV figures
    for fname, fig in figs_iv_set(v, i, linthresh=LINTHRESH).items():
        save_png(fig, OUTDIR, fname)

    # No plt.show()

if __name__ == "__main__":
    main()
