# Quick Start Guide for Windows

Since you're on Windows, the easiest way to compile and run this project is using **WSL** (Windows Subsystem for Linux), which you already have installed!

## Step 1: Install Build Tools in WSL (One-time setup)

Open PowerShell and run:
```powershell
wsl sudo apt-get update
wsl sudo apt-get install build-essential
```

## Step 2: Compile the Programs

**Option A: Use the batch file (easiest)**
```powershell
.\make_wsl.bat
```

**Option B: Use WSL directly**
```powershell
wsl bash -c "cd /mnt/c/Users/amine/Desktop/ClusteringDash && make all"
```

**Option C: Open WSL terminal**
```powershell
wsl
cd /mnt/c/Users/amine/Desktop/ClusteringDash
make all
```

## Step 3: Test the Program

```powershell
wsl ./matrix_multiply 128 4 0
```

This tests a 128x128 matrix with 4 threads using static scheduling.

## Step 4: Run Benchmarks

```powershell
wsl bash run_benchmarks.sh
```

This will take a while as it tests all combinations of:
- Matrix sizes: 128, 256, 512, 1024, 2048
- Thread counts: 1, 4, 8, 12, 16
- Static and dynamic scheduling
- Various chunk sizes

## Step 5: Generate Plots

From Windows PowerShell (Python works on Windows):
```powershell
python plot_results.py
```

Or from WSL:
```powershell
wsl python3 plot_results.py
```

## Quick Commands Reference

```powershell
# Compile
.\make_wsl.bat

# Quick test
wsl ./matrix_multiply 128 4 0

# Run benchmarks
wsl bash run_benchmarks.sh

# Generate plots
python plot_results.py

# Clean up
wsl bash -c "cd /mnt/c/Users/amine/Desktop/ClusteringDash && make clean"
```

## Troubleshooting

**If compilation fails:**
- Make sure build-essential is installed: `wsl sudo apt-get install build-essential`

**If Python plots don't work:**
- Install dependencies: `pip install pandas matplotlib numpy`

**If you prefer native Windows compilation:**
- See `INSTALL_PTHREADS_WINDOWS.md` for instructions on installing pthreads for MinGW

