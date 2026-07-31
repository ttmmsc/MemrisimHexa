# -*- coding: utf-8 -*-
"""
Created on Mon Aug 25 15:38:35 2025

@author: ohio.edu
"""

import numpy as np
import matplotlib.pyplot as plt

# Load data (skip header line)
data = np.loadtxt("IV0.dat", skiprows=1)

time = data[:, 0]
volt = data[:, 1]
current = data[:, 2]

# --- Plot 1: Voltage vs Time ---
plt.figure()
plt.plot(time, volt, label="Voltage", color="blue")
plt.xlabel("Time")
plt.ylabel("Voltage (V)")
plt.title("Voltage vs Time")
plt.grid(True)
plt.legend()

# --- Plot 2: Current vs Time (log scale) ---
plt.figure()
plt.plot(time, current, label="Current", color="red")
plt.xlabel("Time")
plt.ylabel("Current (A)")
plt.title("Current vs Time (log scale)")
plt.yscale("log")
plt.grid(True, which="both")
plt.legend()

# --- Plot 3: Voltage & Current vs Time ---
plt.figure()
plt.plot(time, volt, label="Voltage", color="blue")
plt.plot(time, current, label="Current", color="red")
plt.xlabel("Time")
plt.ylabel("Value")
plt.title("Voltage and Current vs Time")
plt.grid(True)
plt.legend()

# --- Plot 4: I–V Curve (Current vs Voltage, log scale) ---
plt.figure()
plt.plot(volt, current, marker="o", linestyle="-", color="green")
plt.xlabel("Voltage (V)")
plt.ylabel("Current (A)")
plt.title("I–V Curve (log scale)")
plt.yscale("log")
plt.grid(True, which="both")

plt.show()
