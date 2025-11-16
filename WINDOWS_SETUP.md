# Windows Setup Guide

Since you're on Windows, here are the options to run this project:

## Option 1: Using WSL (Windows Subsystem for Linux) - Recommended

1. Install WSL2 if you haven't already:
   ```powershell
   wsl --install
   ```

2. Open WSL terminal and navigate to your project:
   ```bash
   cd /mnt/c/Users/amine/Desktop/ClusteringDash
   ```

3. Install build tools:
   ```bash
   sudo apt-get update
   sudo apt-get install build-essential
   ```

4. Install Python dependencies:
   ```bash
   pip3 install pandas matplotlib numpy
   ```

5. Build and run:
   ```bash
   make all
   make run-benchmarks
   make plot
   ```

## Option 2: Using MinGW-w64

1. Install MinGW-w64:
   - Download from: https://www.mingw-w64.org/downloads/
   - Or use MSYS2: https://www.msys2.org/

2. Add MinGW to your PATH

3. Compile:
   ```bash
   gcc -o matrix_multiply.exe matrix_multiply.c -lpthread -lm -O3
   gcc -o benchmark.exe benchmark.c -lpthread -lm -O3
   ```

4. Run benchmarks:
   ```cmd
   run_benchmarks.bat
   ```

5. Generate plots:
   ```cmd
   python plot_results.py
   ```

## Option 3: Using Visual Studio with pthreads

1. Install pthreads for Windows:
   - Download from: https://sourceware.org/pthreads-win32/
   - Extract and add to your project

2. Compile with Visual Studio or use the provided batch file

## Quick Test

To quickly verify everything works:

```bash
# Compile quick test
gcc -o quick_test.exe quick_test.c -lpthread -lm -O3

# Run test
./quick_test.exe
```

Or use the main program:
```bash
# Compile
gcc -o matrix_multiply.exe matrix_multiply.c -lpthread -lm -O3

# Test with 128x128 matrix, 4 threads, static scheduling
./matrix_multiply.exe 128 4 0
```

## Notes

- On Windows, pthreads may need to be installed separately (except in WSL)
- The batch file (`run_benchmarks.bat`) is provided for Windows
- Python scripts should work the same on Windows
- For best performance, use WSL2 or a native Linux environment

