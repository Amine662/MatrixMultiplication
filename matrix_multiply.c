#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <string.h>
#include <sys/time.h>
#include <math.h>

// Structure to hold thread arguments
typedef struct {
    double **A;
    double **B;
    double **C;
    int n;              // Matrix size (n x n)
    int start_row;      // Starting row for this thread
    int end_row;        // Ending row for this thread
    int chunk_size;     // Chunk size for dynamic scheduling
    int schedule_type;  // 0 = static, 1 = dynamic
    int *next_row;      // Pointer to next row for dynamic scheduling
    pthread_mutex_t *mutex; // Mutex for dynamic scheduling
} thread_args_t;

// Global variables for dynamic scheduling
int next_row = 0;
pthread_mutex_t row_mutex = PTHREAD_MUTEX_INITIALIZER;

// Allocate a 2D matrix
double **allocate_matrix(int n) {
    double **matrix = (double **)malloc(n * sizeof(double *));
    for (int i = 0; i < n; i++) {
        matrix[i] = (double *)malloc(n * sizeof(double));
    }
    return matrix;
}

// Free a 2D matrix
void free_matrix(double **matrix, int n) {
    for (int i = 0; i < n; i++) {
        free(matrix[i]);
    }
    free(matrix);
}

// Initialize matrix with random values
void init_matrix(double **matrix, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            matrix[i][j] = (double)rand() / RAND_MAX;
        }
    }
}

// Sequential matrix multiplication (for baseline)
void matrix_multiply_sequential(double **A, double **B, double **C, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            C[i][j] = 0.0;
            for (int k = 0; k < n; k++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
}

// Get next chunk of rows for dynamic scheduling
int get_next_chunk(int chunk_size, int n) {
    pthread_mutex_lock(&row_mutex);
    int start = next_row;
    if (start >= n) {
        pthread_mutex_unlock(&row_mutex);
        return -1; // No more work
    }
    next_row = (next_row + chunk_size < n) ? next_row + chunk_size : n;
    pthread_mutex_unlock(&row_mutex);
    return start;
}

// Thread function for parallel matrix multiplication
void *matrix_multiply_thread(void *arg) {
    thread_args_t *args = (thread_args_t *)arg;
    
    if (args->schedule_type == 0) {
        // Static scheduling: process assigned rows
        for (int i = args->start_row; i < args->end_row; i++) {
            for (int j = 0; j < args->n; j++) {
                args->C[i][j] = 0.0;
                for (int k = 0; k < args->n; k++) {
                    args->C[i][j] += args->A[i][k] * args->B[k][j];
                }
            }
        }
    } else {
        // Dynamic scheduling: get chunks dynamically
        int start_row;
        while ((start_row = get_next_chunk(args->chunk_size, args->n)) != -1) {
            int end_row = (start_row + args->chunk_size < args->n) ? 
                          start_row + args->chunk_size : args->n;
            for (int i = start_row; i < end_row; i++) {
                for (int j = 0; j < args->n; j++) {
                    args->C[i][j] = 0.0;
                    for (int k = 0; k < args->n; k++) {
                        args->C[i][j] += args->A[i][k] * args->B[k][j];
                    }
                }
            }
        }
    }
    
    return NULL;
}

// Parallel matrix multiplication
double matrix_multiply_parallel(double **A, double **B, double **C, int n, 
                                 int num_threads, int schedule_type, int chunk_size) {
    pthread_t *threads = (pthread_t *)malloc(num_threads * sizeof(pthread_t));
    thread_args_t *args = (thread_args_t *)malloc(num_threads * sizeof(thread_args_t));
    
    // Reset next_row for dynamic scheduling
    if (schedule_type == 1) {
        next_row = 0;
    }
    
    struct timeval start, end;
    gettimeofday(&start, NULL);
    
    if (schedule_type == 0) {
        // Static scheduling: divide rows evenly
        int rows_per_thread = n / num_threads;
        int remainder = n % num_threads;
        int current_row = 0;
        
        for (int i = 0; i < num_threads; i++) {
            args[i].A = A;
            args[i].B = B;
            args[i].C = C;
            args[i].n = n;
            args[i].start_row = current_row;
            args[i].end_row = current_row + rows_per_thread + (i < remainder ? 1 : 0);
            args[i].schedule_type = 0;
            args[i].chunk_size = chunk_size;
            
            current_row = args[i].end_row;
            
            pthread_create(&threads[i], NULL, matrix_multiply_thread, &args[i]);
        }
    } else {
        // Dynamic scheduling: all threads share work queue
        for (int i = 0; i < num_threads; i++) {
            args[i].A = A;
            args[i].B = B;
            args[i].C = C;
            args[i].n = n;
            args[i].schedule_type = 1;
            args[i].chunk_size = chunk_size;
            
            pthread_create(&threads[i], NULL, matrix_multiply_thread, &args[i]);
        }
    }
    
    // Wait for all threads to complete
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }
    
    gettimeofday(&end, NULL);
    
    double elapsed = (end.tv_sec - start.tv_sec) * 1000.0 + 
                     (end.tv_usec - start.tv_usec) / 1000.0;
    
    free(threads);
    free(args);
    
    return elapsed;
}

int main(int argc, char *argv[]) {
    if (argc < 4) {
        printf("Usage: %s <matrix_size> <num_threads> <schedule_type> [chunk_size]\n", argv[0]);
        printf("  schedule_type: 0 = static, 1 = dynamic\n");
        printf("  chunk_size: required for dynamic scheduling\n");
        return 1;
    }
    
    int n = atoi(argv[1]);
    int num_threads = atoi(argv[2]);
    int schedule_type = atoi(argv[3]);
    int chunk_size = (argc > 4) ? atoi(argv[4]) : 1;
    
    if (schedule_type == 1 && chunk_size <= 0) {
        printf("Error: chunk_size must be > 0 for dynamic scheduling\n");
        return 1;
    }
    
    // Allocate matrices
    double **A = allocate_matrix(n);
    double **B = allocate_matrix(n);
    double **C = allocate_matrix(n);
    
    // Initialize matrices
    srand(42); // Fixed seed for reproducibility
    init_matrix(A, n);
    init_matrix(B, n);
    
    // Run parallel multiplication
    double parallel_time = matrix_multiply_parallel(A, B, C, n, num_threads, 
                                                     schedule_type, chunk_size);
    
    // Verify correctness with sequential version (for small matrices only)
    if (n <= 512) {
        double **C_seq = allocate_matrix(n);
        struct timeval start, end;
        gettimeofday(&start, NULL);
        matrix_multiply_sequential(A, B, C_seq, n);
        gettimeofday(&end, NULL);
        double seq_time = (end.tv_sec - start.tv_sec) * 1000.0 + 
                          (end.tv_usec - start.tv_usec) / 1000.0;
        
        // Check correctness
        int correct = 1;
        double tolerance = 1e-5;
        for (int i = 0; i < n && correct; i++) {
            for (int j = 0; j < n && correct; j++) {
                if (fabs(C[i][j] - C_seq[i][j]) > tolerance) {
                    correct = 0;
                    printf("ERROR: Results don't match at [%d][%d]: %f vs %f\n", 
                           i, j, C[i][j], C_seq[i][j]);
                }
            }
        }
        
        if (correct) {
            printf("Verification: PASSED\n");
        }
        
        double speedup = seq_time / parallel_time;
        double efficiency = speedup / num_threads;
        
        printf("Matrix size: %d x %d\n", n, n);
        printf("Threads: %d\n", num_threads);
        printf("Schedule: %s\n", schedule_type == 0 ? "static" : "dynamic");
        if (schedule_type == 1) {
            printf("Chunk size: %d\n", chunk_size);
        }
        printf("Sequential time: %.3f ms\n", seq_time);
        printf("Parallel time: %.3f ms\n", parallel_time);
        printf("Speedup: %.3f\n", speedup);
        printf("Efficiency: %.3f\n", efficiency);
        
        free_matrix(C_seq, n);
    } else {
        printf("Matrix size: %d x %d\n", n, n);
        printf("Threads: %d\n", num_threads);
        printf("Schedule: %s\n", schedule_type == 0 ? "static" : "dynamic");
        if (schedule_type == 1) {
            printf("Chunk size: %d\n", chunk_size);
        }
        printf("Parallel time: %.3f ms\n", parallel_time);
    }
    
    // Free matrices
    free_matrix(A, n);
    free_matrix(B, n);
    free_matrix(C, n);
    
    return 0;
}

