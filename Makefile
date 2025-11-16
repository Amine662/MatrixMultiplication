CC = gcc
CFLAGS = -Wall -O3 -pthread
LDFLAGS = -lpthread -lm

# Target executables
TARGETS = matrix_multiply benchmark

.PHONY: all clean run-benchmarks plot

all: $(TARGETS)

matrix_multiply: matrix_multiply.c
	$(CC) $(CFLAGS) -o $@ $< $(LDFLAGS)

benchmark: benchmark.c
	$(CC) $(CFLAGS) -o $@ $< $(LDFLAGS)

clean:
	rm -f $(TARGETS) *.o benchmark_results.csv
	rm -rf plots
	rm -f analysis_report.txt

run-benchmarks: benchmark
	@echo "Running benchmarks (this may take a while)..."
	@chmod +x run_benchmarks.sh
	@./run_benchmarks.sh

plot: benchmark_results.csv
	@echo "Generating plots..."
	@python3 plot_results.py

# Quick test with a small matrix
test: matrix_multiply
	@echo "Testing with 128x128 matrix, 4 threads, static scheduling:"
	@./matrix_multiply 128 4 0

help:
	@echo "Available targets:"
	@echo "  all              - Build all executables"
	@echo "  matrix_multiply  - Build main matrix multiplication program"
	@echo "  benchmark        - Build benchmark program"
	@echo "  run-benchmarks   - Run full benchmark suite"
	@echo "  plot             - Generate plots from benchmark results"
	@echo "  test             - Quick test with small matrix"
	@echo "  clean            - Remove all generated files"

