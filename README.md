# Phantasmo
Code used for the results in Phantasmo

conv_1out.cpp:
  Compile with: g++ -std=c++20 -O3 -o output.exe conv_1out.cpp
  Run with: ./output.exe
  
  Contains the code used to get the MDP of all the complicated free qt-differentials that have a single fixed output.
  To run it for different number of inputs, a different section of the code has to be uncommented.
  Outputs its results to the terminal.

conv_3in_2out.cpp:
  Compile with: g++ -std=c++20 -O3 -o output.exe conv_3in_2out.cpp
  Run with: ./output.exe
  
  Contains the code used to get the MDP of complicated free qt-differentials with 3 active inputs and 2 fixed outputs.
  To run it for different cases, the variables first_cor and second_cor have to be adapted within the for loops. An example of how to do this is shown in conv_4in_2out.cpp.
  Outputs its results to a file named "numbers_3in_2out.txt"

conv_4in_2out.cpp:
  Compile with: g++ -std=c++20 -O3 -o output.exe conv_4in_2out.cpp
  Run with: ./output.exe
  
  Contains the code used to get the MDP of complicated free qt-differentials with 4 active inputs and 2 fixed outputs.
  To run it for different cases, the variables first_cor and second_cor have to be adapted within the for loops.
  Outputs its results to a file named "numbers_4in_2out.txt"

create_all_checkpoint_files.py:
  Run with: python3 create_all_checkpoint_files.py

  Creates the checkpoint files used by cuda_conv_split.cu so that it does not have to redo all of its work if it gets stopped for some reason.
  Note: This has be run before cuda_conv_split.cu.

cuda_conv_split.cu:
  Compile with: nvcc -O3 -arch=sm_xx -Xcompiler "-march=native" -o output.exe conv_4in_2out.cpp
  Here xx depends on the model of the GPU it runs on.
  Run with: ./output.exe B_0
  Here the B_0 has to be supplied, and then the program runs only for that single B_0 and over all possible B_1, B_2, and B_3.
  Note that this program uses around 20GB of VRAM.
  
  Contains the code used to get the MDP of complicated free qt-differentials with 4 active inputs and 3 fixed outputs.
  Outputs its results to a file named "number_4in_3out.txt"


The files "fft.hpp", "walsh_hadamard_transform.hpp", and "xor_convolution.hpp" are used for conv_1out.cpp.
Source: https://github.com/sotanishy/cp-library-cpp/tree/1175ff88cf60d3ef46712d87589c47726eaa3458/convolution
