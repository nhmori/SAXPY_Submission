#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include "kernel.h"

double get_time() {
    return (double)clock() / CLOCKS_PER_SEC;
}

void run_test(int n, int test_num, int power) {
    printf("\n--- Test %d: n = %d, power = %d ---\n", test_num, n, power);

    float* X = (float*)malloc(n * sizeof(float));
    float* Y = (float*)malloc(n * sizeof(float));
    float* Z_c = (float*)malloc(n * sizeof(float));
    float* Z_asm = (float*)malloc(n * sizeof(float));

    if (!X || !Y || !Z_c || !Z_asm) {
        printf("Memory allocation failed.\n");
        return;
    }

    float A = 2.0f;
    for (int i = 0; i < n; i++) {
        X[i] = (float)rand() / RAND_MAX * 10.0f;
        Y[i] = (float)rand() / RAND_MAX * 10.0f;
    }

    double total_time_c = 0;
    for (int r = 0; r < 30; r++) {
        double start = get_time();
        saxpy_c(n, A, X, Y, Z_c);
        double end = get_time();
        total_time_c += (end - start);
    }

    double total_time_asm = 0;
    for (int r = 0; r < 30; r++) {
        double start = get_time();
        saxpy_asm(n, A, X, Y, Z_asm);
        double end = get_time();
        total_time_asm += (end - start);
    }

    double avg_c = (total_time_c / 30.0) * 1000.0;
    double avg_asm = (total_time_asm / 30.0) * 1000.0;

    printf("First 10 elements (C):   ");
    for (int i = 0; i < 10 && i < n; i++) printf("%.2f ", Z_c[i]);
    printf("\n");

    printf("First 10 elements (ASM): ");
    for (int i = 0; i < 10 && i < n; i++) printf("%.2f ", Z_asm[i]);
    printf("\n");

    int matching = 1;
    for (int i = 0; i < n; i++) {
        if (Z_c[i] != Z_asm[i]) { matching = 0; break; }
    }

    if (matching) printf("Correctness Check: PASSED\n");
    else printf("Correctness Check: FAILED\n");

    printf("Avg Time C:   %.4f ms\n", avg_c);
    printf("Avg Time ASM: %.4f ms\n", avg_asm);

    free(X); free(Y); free(Z_c); free(Z_asm);
}

int main() {
    srand((unsigned int)time(NULL));
    run_test(1 << 20, 1, 20);
    run_test(1 << 24, 2, 24);
    run_test(1 << 30, 3, 30);
    printf("\nTests completed.\n");
    getchar();
    return 0;
}