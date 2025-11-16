@echo off
REM Benchmark script for matrix multiplication (Windows)
REM Tests different matrix sizes, thread counts, and scheduling strategies

echo Running matrix multiplication benchmarks...
echo This may take a while...

REM Matrix sizes to test
set SIZES=128 256 512 1024 2048

REM Thread counts to test
set THREADS=1 4 8 12 16

REM Chunk sizes for dynamic scheduling
set CHUNKS=1 4 8 16 32

REM Output file
set OUTPUT=benchmark_results.csv

REM Create header
echo size,threads,schedule,chunk_size,seq_time,parallel_time,speedup,efficiency > %OUTPUT%

REM Compile benchmark program
echo Compiling benchmark program...
gcc -o benchmark.exe benchmark.c -lpthread -lm -O3

if errorlevel 1 (
    echo Compilation failed!
    exit /b 1
)

REM Run benchmarks
for %%s in (%SIZES%) do (
    echo Testing matrix size: %%sx%%s
    
    REM Test with 1 thread (baseline)
    echo   Running with 1 thread...
    benchmark.exe %%s 1 0 1 >> %OUTPUT%
    
    REM Test static scheduling with different thread counts
    for %%t in (%THREADS%) do (
        if not %%t==1 (
            echo   Running static scheduling with %%t threads...
            benchmark.exe %%s %%t 0 1 >> %OUTPUT%
        )
    )
    
    REM Test dynamic scheduling with different thread counts and chunk sizes
    for %%t in (%THREADS%) do (
        if not %%t==1 (
            for %%c in (%CHUNKS%) do (
                echo   Running dynamic scheduling with %%t threads, chunk size %%c...
                benchmark.exe %%s %%t 1 %%c >> %OUTPUT%
            )
        )
    )
)

echo Benchmarks complete! Results saved to %OUTPUT%
echo Run 'python plot_results.py' to generate plots.

