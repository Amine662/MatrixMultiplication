@echo off
REM Helper script to run commands in WSL
REM Usage: run_wsl.bat <command>

if "%1"=="" (
    echo Usage: run_wsl.bat ^<command^>
    echo Example: run_wsl.bat "make all"
    exit /b 1
)

wsl bash -c "cd /mnt/c/Users/amine/Desktop/ClusteringDash && %*"

