#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/time.h>
#include <math.h>

// Structure to hold thread arguments
typedef struct {
    double **A;
    double **B;
    double **C;
    int n;
    int start_row;
    int end_row;
    int chunk_size;
    int schedule_type;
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

// Sequential matrix multiplication
double matrix_multiply_sequential(double **A, double **B, double **C, int n) {
    struct timeval start, end;
    gettimeofday(&start, NULL);
    
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            C[i][j] = 0.0;
            for (int k = 0; k < n; k++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
    
    gettimeofday(&end, NULL);
    return (end.tv_sec - start.tv_sec) * 1000.0 + 
           (end.tv_usec - start.tv_usec) / 1000.0;
}

// Get next chunk for dynamic scheduling
int get_next_chunk(int chunk_size, int n) {
    pthread_mutex_lock(&row_mutex);
    int start = next_row;
    if (start >= n) {
        pthread_mutex_unlock(&row_mutex);
        return -1;
    }
    next_row = (next_row + chunk_size < n) ? next_row + chunk_size : n;
    pthread_mutex_unlock(&row_mutex);
    return start;
}

// Thread function
void *matrix_multiply_thread(void *arg) {
    thread_args_t *args = (thread_args_t *)arg;
    
    if (args->schedule_type == 0) {
        // Static scheduling
        for (int i = args->start_row; i < args->end_row; i++) {
            for (int j = 0; j < args->n; j++) {
                args->C[i][j] = 0.0;
                for (int k = 0; k < args->n; k++) {
                    args->C[i][j] += args->A[i][k] * args->B[k][j];
                }
            }
        }
    } else {
        // Dynamic scheduling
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
    
    if (schedule_type == 1) {
        next_row = 0;
    }
    
    struct timeval start, end;
    gettimeofday(&start, NULL);
    
    if (schedule_type == 0) {
        // Static scheduling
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
        // Dynamic scheduling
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
        return 1;
    }
    
    int n = atoi(argv[1]);
    int num_threads = atoi(argv[2]);
    int schedule_type = atoi(argv[3]);
    int chunk_size = (argc > 4) ? atoi(argv[4]) : 1;
    
    // Allocate matrices
    double **A = allocate_matrix(n);
    double **B = allocate_matrix(n);
    double **C = allocate_matrix(n);
    
    // Initialize matrices
    srand(42);
    init_matrix(A, n);
    init_matrix(B, n);
    
    // Run parallel multiplication
    double parallel_time = matrix_multiply_parallel(A, B, C, n, num_threads, 
                                                     schedule_type, chunk_size);
    
    // Get sequential time for comparison
    double **C_seq = allocate_matrix(n);
    double seq_time = matrix_multiply_sequential(A, B, C_seq, n);
    
    double speedup = seq_time / parallel_time;
    double efficiency = speedup / num_threads;
    
    // Output in CSV format: size,threads,schedule,chunk_size,seq_time,parallel_time,speedup,efficiency
    printf("%d,%d,%d,%d,%.3f,%.3f,%.3f,%.3f\n", 
           n, num_threads, schedule_type, chunk_size, 
           seq_time, parallel_time, speedup, efficiency);
    
    free_matrix(A, n);
    free_matrix(B, n);
    free_matrix(C, n);
    free_matrix(C_seq, n);
    
    return 0;
}

