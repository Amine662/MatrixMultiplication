#!/bin/bash

# Benchmark script for matrix multiplication
# Tests different matrix sizes, thread counts, and scheduling strategies

echo "Running matrix multiplication benchmarks..."
echo "This may take a while..."

# Matrix sizes to test
SIZES=(128 256 512 1024 2048)

# Thread counts to test
THREADS=(1 4 8 12 16)

# Chunk sizes for dynamic scheduling
CHUNKS=(1 4 8 16 32)

# Output file
OUTPUT="benchmark_results.csv"

# Create header
echo "size,threads,schedule,chunk_size,seq_time,parallel_time,speedup,efficiency" > $OUTPUT

# Compile benchmark program
echo "Compiling benchmark program..."
gcc -o benchmark benchmark.c -lpthread -lm -O3

if [ $? -ne 0 ]; then
    echo "Compilation failed!"
    exit 1
fi

# Run benchmarks
for size in "${SIZES[@]}"; do
    echo "Testing matrix size: ${size}x${size}"
    
    # Test with 1 thread (baseline)
    echo "  Running with 1 thread..."
    ./benchmark $size 1 0 1 >> $OUTPUT
    
    # Test static scheduling with different thread counts
    for threads in "${THREADS[@]}"; do
        if [ $threads -eq 1 ]; then
            continue  # Already tested
        fi
        echo "  Running static scheduling with $threads threads..."
        ./benchmark $size $threads 0 1 >> $OUTPUT
    done
    
    # Test dynamic scheduling with different thread counts and chunk sizes
    for threads in "${THREADS[@]}"; do
        if [ $threads -eq 1 ]; then
            continue
        fi
        for chunk in "${CHUNKS[@]}"; do
            echo "  Running dynamic scheduling with $threads threads, chunk size $chunk..."
            ./benchmark $size $threads 1 $chunk >> $OUTPUT
        done
    done
done

echo "Benchmarks complete! Results saved to $OUTPUT"
echo "Run 'python plot_results.py' to generate plots."

