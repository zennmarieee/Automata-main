#!/bin/bash

echo "Building Formal Languages & Automata Simulator..."
echo

if [ -d "build" ]; then
    rm -rf build
fi

mkdir build
cd build

echo "Configuring with CMake..."
cmake .. || exit 1

echo
echo "Building project..."
cmake --build . || exit 1

echo
echo "Build successful!"
echo "Executable: build/FormalLanguagesAutomata"
cd ..

