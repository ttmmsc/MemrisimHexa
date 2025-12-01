# Modification work of the original MemriSim code
# December 2025


# Copyright (c) 2024 Shuwei Zhai, Wenjin Gao, Guoxiang Zhi, Tianzhao Li, Wenzhen Dou, and Miao Zhou

======================================

# Usage

Here, we introduce how to use MemriSim.
The example directory is also helpful as tutorials. See "example/README_ex.txt" and each example directory for more information.

0. Preparation

   In order to use MemriSim, you need to build the C++ environment. You may use Visual Studio for Windows or gcc for Linux. 

1. Compile MemriSim

   Go to the ./src directory, then you can compile MemriSim. 
   For Linux:
      Use "g++ *.cpp -o MemriSim.o -std=c++11" to compile.

   For Windows:
      Create a Vsiual Studio project and compile MemriSim. Or, we have provided a compiled file "MemriSim.exe" in ./pre-compiled. 

2. Run MemriSim

   Create a new directory. Put the complied file, "IN", "PARA", ("final") into the directory. Then, run the complied file. 

======================================

# Contents

src:
The source directory. The C++ source files are here. 

example:
The directory to store example files.
There are some input files for the simulations.
See example/README_ex.txt for detailed information. 

pre-compiled: 
The compiled file used for simulation. 

======================================



