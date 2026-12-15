/*
 * mul.c - Matrix multiply C = A * B
 *
 * Each multiply function must have a prototype of the form:
 * void mul(int M, int N, int A[N][M], int B[M][N], int C[N][N]);
 *
 * A multiply function is evaluated by counting the number of misses
 * on a 1KB direct mapped cache with a block size of 32 bytes.
 */
#include <stdio.h>
#include "cachelab.h"

int is_mul(int M, int N, int A[N][M], int B[M][N], int C[N][N]);

/*
 * mul_submit - This is the solution multiply function that you will be
 *     graded on for Part C of the assignment. Do not change the
 *     description string "Multiply submission", as the driver searches
 *     for that string to identify the multiply function to be graded.
 *     C starts out holding garbage, so every element of C must be written.
 */
char mul_submit_desc[] = "Multiply submission";
void mul_submit(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    if (N % 8) {
        for (int i = 0; i < N; ++i)
            for (int j = 0; j < N; ++j) {
                C[i][j] = 0;
                for (int k = 0; k < M; ++k)
                    C[i][j] += A[i][k] * B[k][j];
            }
        return;
    }
    /* Share each B line across two output rows. */
    for (int i = 0; i < N; i += 2) {
        for (int j = 0; j < N; j += 8) {
            int s00 = 0, s01 = 0, s02 = 0, s03 = 0, s04 = 0, s05 = 0, s06 = 0, s07 = 0;
            int s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0;
            for (int k = 0; k < M; ++k) {
                /* For aligned 32x32 matrices only the diagonal 8x8 tile
                   can map A and B to the same line. Spill one sum briefly
                   to keep the conflicting A scalar in a register. */
                if (M == 32 && N == 32 && k / 8 == j / 8 &&
                    (k % 8 == i % 8 || k % 8 == (i + 1) % 8)) {
                    C[i + 1][j + 7] = s17;
                    s17 = A[i][k];
                    s00 += s17 * B[k][j + 0];
                    s01 += s17 * B[k][j + 1];
                    s02 += s17 * B[k][j + 2];
                    s03 += s17 * B[k][j + 3];
                    s04 += s17 * B[k][j + 4];
                    s05 += s17 * B[k][j + 5];
                    s06 += s17 * B[k][j + 6];
                    s07 += s17 * B[k][j + 7];
                    s17 = A[i + 1][k];
                    s10 += s17 * B[k][j + 0];
                    s11 += s17 * B[k][j + 1];
                    s12 += s17 * B[k][j + 2];
                    s13 += s17 * B[k][j + 3];
                    s14 += s17 * B[k][j + 4];
                    s15 += s17 * B[k][j + 5];
                    s16 += s17 * B[k][j + 6];
                    s17 = C[i + 1][j + 7] + s17 * B[k][j + 7];
                    continue;
                }
                s00 += A[i + 0][k] * B[k][j + 0];
                s01 += A[i + 0][k] * B[k][j + 1];
                s02 += A[i + 0][k] * B[k][j + 2];
                s03 += A[i + 0][k] * B[k][j + 3];
                s04 += A[i + 0][k] * B[k][j + 4];
                s05 += A[i + 0][k] * B[k][j + 5];
                s06 += A[i + 0][k] * B[k][j + 6];
                s07 += A[i + 0][k] * B[k][j + 7];
                s10 += A[i + 1][k] * B[k][j + 0];
                s11 += A[i + 1][k] * B[k][j + 1];
                s12 += A[i + 1][k] * B[k][j + 2];
                s13 += A[i + 1][k] * B[k][j + 3];
                s14 += A[i + 1][k] * B[k][j + 4];
                s15 += A[i + 1][k] * B[k][j + 5];
                s16 += A[i + 1][k] * B[k][j + 6];
                s17 += A[i + 1][k] * B[k][j + 7];
            }
            C[i + 0][j + 0] = s00;
            C[i + 0][j + 1] = s01;
            C[i + 0][j + 2] = s02;
            C[i + 0][j + 3] = s03;
            C[i + 0][j + 4] = s04;
            C[i + 0][j + 5] = s05;
            C[i + 0][j + 6] = s06;
            C[i + 0][j + 7] = s07;
            C[i + 1][j + 0] = s10;
            C[i + 1][j + 1] = s11;
            C[i + 1][j + 2] = s12;
            C[i + 1][j + 3] = s13;
            C[i + 1][j + 4] = s14;
            C[i + 1][j + 5] = s15;
            C[i + 1][j + 6] = s16;
            C[i + 1][j + 7] = s17;
        }
    }
}

/*
 * mul - A simple baseline multiply function, not optimized for the cache.
 */
char mul_desc[] = "Simple i-j-k multiply";
void mul(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, tmp;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            tmp = 0;
            for (k = 0; k < M; k++)
                tmp += A[i][k] * B[k][j];
            C[i][j] = tmp;
        }
    }
}

/*
 * registerFunctions - This function registers your multiply functions
 *     with the driver. At runtime, the driver will evaluate each of the
 *     registered functions and summarize their performance. This is a
 *     handy way to experiment with different multiply strategies.
 */
void registerFunctions()
{
    /* Register your solution function */
    registerMulFunction(mul_submit, mul_submit_desc);

    /* Register any additional multiply functions */
    registerMulFunction(mul, mul_desc);
}

/*
 * is_mul - This helper function checks if C is the product of A and B.
 *     You can check the correctness of your multiply by calling it
 *     before returning from the multiply function.
 */
int is_mul(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, num;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            num = 0;
            for (k = 0; k < M; k++)
                num += A[i][k] * B[k][j];
            if (num != C[i][j])
                return 0;
        }
    }
    return 1;
}
