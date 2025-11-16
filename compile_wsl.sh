#!/bin/bash
# Compile script for WSL
# Usage: wsl bash compile_wsl.sh

cd /mnt/c/Users/amine/Desktop/ClusteringDash

echo "Compiling in WSL..."
gcc -Wall -O3 -pthread -o matrix_multiply matrix_multiply.c -lpthread -lm
gcc -Wall -O3 -pthread -o benchmark benchmark.c -lpthread -lm

if [ $? -eq 0 ]; then
    echo "Compilation successful!"
    echo "You can now run:"
    echo "  wsl ./matrix_multiply 128 4 0"
    echo "  wsl bash run_benchmarks.sh"
else
    echo "Compilation failed!"
    exit 1
fi

