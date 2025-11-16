@echo off
REM Windows batch file to compile using WSL
REM This allows you to use 'make' commands from Windows PowerShell

echo Compiling using WSL...
wsl bash -c "cd /mnt/c/Users/amine/Desktop/ClusteringDash && make all"

if errorlevel 1 (
    echo.
    echo Compilation failed! Make sure you have build-essential installed in WSL:
    echo   wsl sudo apt-get install build-essential
    exit /b 1
) else (
    echo.
    echo Compilation successful!
    echo.
    echo To run the program, use:
    echo   wsl ./matrix_multiply 128 4 0
    echo.
    echo Or run benchmarks:
    echo   wsl bash run_benchmarks.sh
)

