# Parallel Matrix Multiplication with Pthreads

This project implements parallel matrix multiplication using C and Pthreads, with comprehensive benchmarking and analysis tools.

## Features

- **Parallel matrix multiplication** using Pthreads
- **Two scheduling strategies**: Static and Dynamic
- **Configurable chunk sizes** for dynamic scheduling
- **Comprehensive benchmarking** for different matrix sizes and thread counts
- **Automated plotting** of speedup and efficiency graphs
- **Performance analysis** with detailed reports

## Files

- `matrix_multiply.c` - Main program for testing matrix multiplication
- `benchmark.c` - Benchmarking program that outputs CSV results
- `run_benchmarks.sh` - Shell script to run all benchmarks
- `plot_results.py` - Python script to generate plots and analysis
- `Makefile` - Build configuration

## Requirements

- **C Compiler** (GCC recommended)
- **Pthreads** library (usually included with GCC)
- **Python 3** with packages:
  - pandas
  - matplotlib
  - numpy

Install Python dependencies:
```bash
pip install pandas matplotlib numpy
```

**Note for Windows users**: See `WINDOWS_SETUP.md` for setup instructions. You can use WSL, MinGW, or Visual Studio with pthreads.

## Building

```bash
make all
```

Or build individually:
```bash
make matrix_multiply
make benchmark
```

## Usage

### Manual Testing

Test with specific parameters:
```bash
./matrix_multiply <size> <threads> <schedule_type> [chunk_size]
```

Where:
- `size`: Matrix size (e.g., 128, 256, 512, 1024, 2048)
- `threads`: Number of threads (1, 4, 8, 12, 16, ...)
- `schedule_type`: 0 = static, 1 = dynamic
- `chunk_size`: Required for dynamic scheduling (e.g., 1, 4, 8, 16, 32)

Example:
```bash
./matrix_multiply 512 8 0        # 512x512, 8 threads, static
./matrix_multiply 512 8 1 16     # 512x512, 8 threads, dynamic, chunk=16
```

### Running Full Benchmarks

Run all benchmarks (this will take a while):
```bash
make run-benchmarks
```

Or manually:
```bash
chmod +x run_benchmarks.sh
./run_benchmarks.sh
```

This will:
- Test matrix sizes: 128, 256, 512, 1024, 2048
- Test thread counts: 1, 4, 8, 12, 16
- Test static scheduling
- Test dynamic scheduling with chunk sizes: 1, 4, 8, 16, 32
- Save results to `benchmark_results.csv`

### Generating Plots

After running benchmarks:
```bash
make plot
```

Or:
```bash
python3 plot_results.py
```

This generates:
- Speedup vs threads plots for each matrix size
- Efficiency vs threads plots for each matrix size
- Comparison plots showing all sizes together
- Analysis report (`analysis_report.txt`)

All plots are saved in the `plots/` directory.

## Expected Results and Analysis

### Speedup Behavior

**Expected observations:**

1. **Sub-linear speedup**: Speedup will be less than ideal (linear) due to:
   - Overhead from thread creation and synchronization
   - Memory bandwidth limitations
   - Cache contention between threads
   - Sequential portions of code (Amdahl's Law)

2. **Matrix size impact**:
   - **Smaller matrices (128, 256)**: Lower speedup due to high overhead relative to computation
   - **Medium matrices (512, 1024)**: Better speedup as computation dominates overhead
   - **Large matrices (2048)**: Best speedup, but may hit memory bandwidth limits

3. **Thread count impact**:
   - Speedup increases up to a point (typically 4-8 threads)
   - May plateau or decrease with more threads due to:
     - Resource contention
     - Overhead exceeding benefits
     - Limited parallelism in the problem

### Efficiency Behavior

**Expected observations:**

1. **Decreasing efficiency**: As thread count increases, efficiency typically decreases
   - Efficiency = Speedup / Number of Threads
   - Ideal efficiency = 1.0 (100%)
   - Real efficiency < 1.0 due to overhead

2. **Better efficiency with larger matrices**: More work per thread reduces relative overhead

### Static vs Dynamic Scheduling

**Static Scheduling:**
- **Pros**: Lower overhead, simple implementation
- **Cons**: Potential load imbalance if work distribution is uneven
- **Best for**: Uniform workloads, larger matrices

**Dynamic Scheduling:**
- **Pros**: Better load balancing, adapts to varying work
- **Cons**: Higher synchronization overhead
- **Best for**: Varying workloads, when load imbalance is a concern

**Chunk Size (Dynamic Scheduling):**
- **Small chunks (1-4)**: Better load balancing, but high overhead
- **Medium chunks (8-16)**: Good balance between overhead and load balancing
- **Large chunks (32+)**: Lower overhead, but potential load imbalance
- **Optimal**: Depends on matrix size and thread count

### Scaling Analysis

**Why scaling may not be ideal:**

1. **Amdahl's Law**: Sequential portions limit maximum speedup
   - Even small sequential parts (e.g., 5%) limit speedup to ~20x

2. **Memory bandwidth**: Multiple threads competing for memory access
   - Matrix multiplication is memory-intensive
   - May become bandwidth-bound with many threads

3. **Cache effects**:
   - False sharing between threads
   - Cache misses increase with more threads

4. **Synchronization overhead**:
   - Mutex locks in dynamic scheduling
   - Thread creation/joining overhead

**Expected scaling patterns:**

- **128x128**: Poor scaling (overhead dominates)
- **256x256**: Moderate scaling
- **512x512**: Good scaling (4-8 threads)
- **1024x1024**: Very good scaling (4-12 threads)
- **2048x2048**: Best scaling, but may plateau due to memory bandwidth

## Example Output

After running benchmarks and plotting, you'll see:

1. **CSV file** (`benchmark_results.csv`) with all timing data
2. **Plot files** in `plots/` directory:
   - `speedup_128x128.png`, `speedup_256x256.png`, etc.
   - `efficiency_128x128.png`, `efficiency_256x256.png`, etc.
   - `comparison_static.png`, `comparison_dynamic.png`
3. **Analysis report** (`analysis_report.txt`) with detailed statistics

## Troubleshooting

**Compilation errors:**
- Ensure you have GCC and pthreads installed
- On Linux: `sudo apt-get install build-essential`
- On macOS: Xcode Command Line Tools

**Python errors:**
- Install required packages: `pip install pandas matplotlib numpy`

**Poor performance:**
- Ensure you're using `-O3` optimization (included in Makefile)
- Check CPU core count (don't exceed physical cores)
- Close other CPU-intensive applications

**Memory errors:**
- Large matrices (2048x2048) require significant memory
- Ensure sufficient RAM available

## Clean Up

Remove all generated files:
```bash
make clean
```

## License

This is an educational project for parallel computing analysis.

