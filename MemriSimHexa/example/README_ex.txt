# Copyright (c) 2024 Shuwei Zhai, Wenjin Gao, Guoxiang Zhi, Tianzhao Li, Wenzhen Dou, Miao Zhou

======================================


Here, MemriSim/example is the directory which stores some input files of MemriSim as examples.


======================================

# Contents

Al2O3:
Calculate the I-V curve of an Al2O3-based device. OptA and OptB are alternate parameter sets.

HfO2:
Calculate the I-V curve of TiN/HfO2/Pt device with different reset voltage.

HfO2/multilayer_TaOx_HfO2:
Calculate the I-V curve of a Ti/TaOx/HfO2/Pt device using per-layer kMC
energetics (NUM_LAYERS / LAYER*_* keys in PARA) instead of one uniform
oxide layer. See project.md for details.

TaOx
Calculate the I-V curve of Pt/TaOx/Pt device.

TaOx&HfO2
Calculate the I-V curve of Ti/TaOx/HfO2/Pt device.

transient_response
Calculate the transient response of TiN/HfO2/Pt device.

======================================

# To obtain simulation results

Put the compiled file into the example directory. Then run the compiled file. 

======================================
