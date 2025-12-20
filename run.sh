#!/bin/bash

# Stop on first error
set -e

# If CXX is not set, default to g++
: ${CXX:=g++}

# Compile the program
$CXX -std=c++17 -O2 -o filesystem Time-Travelling_File_System.cpp

# Run the program
./filesystem

