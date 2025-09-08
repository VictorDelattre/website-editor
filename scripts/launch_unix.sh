#!/bin/bash

if [[ -f "CMakeLists.txt" ]]; then
    cmake -G "Unix Makefiles" -B "./build" .
    cd build
    make
    cd ..
    exit 0
elif [[ -f "../CMakeLists.txt" ]]; then
    cd ..
    cmake -G "Unix Makefiles" -B "./build" .
    cd build
    make
    cd ..
    exit 0
else
    echo "Couldn't find CMake file"
    exit 1
fi;
