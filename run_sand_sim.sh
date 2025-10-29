#!/bin/bash

# Create build dir for bin objs
mkdir -p build && cd build

# Build with cmake
cmake ..

# Make project
make

# Run Simulation
./sand_sim
