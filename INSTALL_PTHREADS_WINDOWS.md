# Installing Pthreads on Windows

You have two options:

## Option 1: Use WSL (Recommended - Easiest)

Since you already have WSL2 installed, this is the easiest approach:

1. **Open WSL terminal:**
   ```powershell
   wsl
   ```

2. **Navigate to your project:**
   ```bash
   cd /mnt/c/Users/amine/Desktop/ClusteringDash
   ```

3. **Install build tools (if not already installed):**
   ```bash
   sudo apt-get update
   sudo apt-get install build-essential
   ```

4. **Compile:**
   ```bash
   make all
   ```

5. **Run benchmarks:**
   ```bash
   make run-benchmarks
   ```

6. **Generate plots (from Windows or WSL):**
   ```bash
   python3 plot_results.py
   ```

**Or use the helper script from Windows PowerShell:**
```powershell
wsl bash compile_wsl.sh
wsl bash run_benchmarks.sh
```

## Option 2: Install pthreads-win32 for MinGW

If you want to compile natively on Windows:

1. **Download pthreads-win32:**
   - Go to: https://sourceforge.net/projects/pthreads4w/
   - Download the latest release (e.g., `pthreads-w32-2-9-1-release.zip`)

2. **Extract and install:**
   - Extract to a folder (e.g., `C:\pthreads`)
   - Copy header files to MinGW include directory:
     ```powershell
     copy C:\pthreads\Pre-built.2\include\* C:\MinGW\include\
     ```
   - Copy library files to MinGW lib directory:
     ```powershell
     copy C:\pthreads\Pre-built.2\lib\x86\* C:\MinGW\lib\
     ```
   - Copy DLL to Windows system directory or project folder:
     ```powershell
     copy C:\pthreads\Pre-built.2\dll\x86\pthreadVC2.dll C:\Windows\System32\
     ```

3. **Update Makefile** (or compile manually):
   ```bash
   gcc -Wall -O3 -o matrix_multiply matrix_multiply.c -lpthreadVC2 -lm
   ```

## Option 3: Use MSYS2 (Alternative MinGW Distribution)

MSYS2 comes with pthreads pre-installed:

1. **Download and install MSYS2:**
   - https://www.msys2.org/

2. **Open MSYS2 terminal and install tools:**
   ```bash
   pacman -S mingw-w64-x86_64-gcc
   pacman -S make
   ```

3. **Compile:**
   ```bash
   make all
   ```

## Recommendation

**Use WSL** - it's the easiest and most reliable option since you already have it installed. It provides a native Linux environment with full pthreads support.

