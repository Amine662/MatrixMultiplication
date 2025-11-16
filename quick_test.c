/*
 * Quick test program to verify matrix multiplication works correctly
 * Compile: gcc -o quick_test quick_test.c -lpthread -lm -O3
 * Run: ./quick_test
 */

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/time.h>
#include <math.h>

double **allocate_matrix(int n) {
    double **matrix = (double **)malloc(n * sizeof(double *));
    for (int i = 0; i < n; i++) {
        matrix[i] = (double *)malloc(n * sizeof(double));
    }
    return matrix;
}

void free_matrix(double **matrix, int n) {
    for (int i = 0; i < n; i++) {
        free(matrix[i]);
    }
    free(matrix);
}

void init_matrix(double **matrix, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            matrix[i][j] = (double)rand() / RAND_MAX;
        }
    }
}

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

typedef struct {
    double **A, **B, **C;
    int n, start_row, end_row;
} thread_args_t;

void *matrix_multiply_thread(void *arg) {
    thread_args_t *args = (thread_args_t *)arg;
    for (int i = args->start_row; i < args->end_row; i++) {
        for (int j = 0; j < args->n; j++) {
            args->C[i][j] = 0.0;
            for (int k = 0; k < args->n; k++) {
                args->C[i][j] += args->A[i][k] * args->B[k][j];
            }
        }
    }
    return NULL;
}

double matrix_multiply_parallel(double **A, double **B, double **C, int n, int num_threads) {
    pthread_t *threads = (pthread_t *)malloc(num_threads * sizeof(pthread_t));
    thread_args_t *args = (thread_args_t *)malloc(num_threads * sizeof(thread_args_t));
    
    int rows_per_thread = n / num_threads;
    int remainder = n % num_threads;
    int current_row = 0;
    
    struct timeval start, end;
    gettimeofday(&start, NULL);
    
    for (int i = 0; i < num_threads; i++) {
        args[i].A = A;
        args[i].B = B;
        args[i].C = C;
        args[i].n = n;
        args[i].start_row = current_row;
        args[i].end_row = current_row + rows_per_thread + (i < remainder ? 1 : 0);
        current_row = args[i].end_row;
        pthread_create(&threads[i], NULL, matrix_multiply_thread, &args[i]);
    }
    
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }
    
    gettimeofday(&end, NULL);
    
    free(threads);
    free(args);
    
    return (end.tv_sec - start.tv_sec) * 1000.0 + (end.tv_usec - start.tv_usec) / 1000.0;
}

int main() {
    int n = 128;
    printf("Testing matrix multiplication with %dx%d matrix...\n", n, n);
    
    double **A = allocate_matrix(n);
    double **B = allocate_matrix(n);
    double **C_seq = allocate_matrix(n);
    double **C_par = allocate_matrix(n);
    
    srand(42);
    init_matrix(A, n);
    init_matrix(B, n);
    
    // Sequential
    struct timeval start, end;
    gettimeofday(&start, NULL);
    matrix_multiply_sequential(A, B, C_seq, n);
    gettimeofday(&end, NULL);
    double seq_time = (end.tv_sec - start.tv_sec) * 1000.0 + (end.tv_usec - start.tv_usec) / 1000.0;
    
    // Parallel (4 threads)
    double par_time = matrix_multiply_parallel(A, B, C_par, n, 4);
    
    // Verify
    int correct = 1;
    double tolerance = 1e-5;
    for (int i = 0; i < n && correct; i++) {
        for (int j = 0; j < n && correct; j++) {
            if (fabs(C_seq[i][j] - C_par[i][j]) > tolerance) {
                correct = 0;
                printf("ERROR: Mismatch at [%d][%d]: seq=%.6f, par=%.6f\n", 
                       i, j, C_seq[i][j], C_par[i][j]);
            }
        }
    }
    
    if (correct) {
        printf("✓ Verification PASSED\n");
        printf("Sequential time: %.3f ms\n", seq_time);
        printf("Parallel time (4 threads): %.3f ms\n", par_time);
        printf("Speedup: %.3f\n", seq_time / par_time);
    } else {
        printf("✗ Verification FAILED\n");
    }
    
    free_matrix(A, n);
    free_matrix(B, n);
    free_matrix(C_seq, n);
    free_matrix(C_par, n);
    
    return correct ? 0 : 1;
}

