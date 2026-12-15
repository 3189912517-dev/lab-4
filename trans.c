/*
 * trans.c - Matrix transpose B = A^T
 *
 * Each transpose function must have a prototype of the form:
 * void trans(int M, int N, int A[N][M], int B[M][N]);
 *
 * A transpose function is evaluated by counting the number of misses
 * on a 1KB direct mapped cache with a block size of 32 bytes.
 */
#include <stdio.h>
#include "cachelab.h"

int is_transpose(int M, int N, int A[N][M], int B[M][N]);

/*
 * transpose_submit - This is the solution transpose function that you
 *     will be graded on for Part B of the assignment. Do not change
 *     the description string "Transpose submission", as the driver
 *     searches for that string to identify the transpose function to
 *     be graded.
 */
char transpose_submit_desc[] = "Transpose submission";
void transpose_submit(int M, int N, int A[N][M], int B[M][N])
{
    int x0, x1, x2, x3, x4, x5, x6, x7;
    if (M != N || (M != 32 && M != 64)) {
        for (int i = 0; i < N; i += 17)
            for (int j = 0; j < M; j += 17)
                for (int r = i; r < i + 17 && r < N; ++r)
                    for (int c = j; c < j + 17 && c < M; ++c)
                        B[c][r] = A[r][c];
        return;
    }
    for (int i = 0; i < N; i += 8) {
        for (int j = 0; j < M; j += 8) {
            for (int r = i; r < i + (M == 32 ? 8 : 4); ++r) {
                x0 = A[r][j + 0];
                x1 = A[r][j + 1];
                x2 = A[r][j + 2];
                x3 = A[r][j + 3];
                x4 = A[r][j + 4];
                x5 = A[r][j + 5];
                x6 = A[r][j + 6];
                x7 = A[r][j + 7];
                B[j + 0][r] = x0;
                B[j + 1][r] = x1;
                B[j + 2][r] = x2;
                B[j + 3][r] = x3;
                if (M == 32) {
                    B[j + 4][r] = x4;
                    B[j + 5][r] = x5;
                    B[j + 6][r] = x6;
                    B[j + 7][r] = x7;
                } else {
                    /* Stage the upper right in the same four B lines. */
                    B[j + 0][r + 4] = x4;
                    B[j + 1][r + 4] = x5;
                    B[j + 2][r + 4] = x6;
                    B[j + 3][r + 4] = x7;
                }
            }
            if (M == 32) continue;
            /* Finish each B line before touching its conflicting partner. */
            for (int c = j; c < j + 4; ++c) {
                x0 = A[i + 4][c];
                x1 = A[i + 5][c];
                x2 = A[i + 6][c];
                x3 = A[i + 7][c];
                x4 = B[c][i + 4];
                x5 = B[c][i + 5];
                x6 = B[c][i + 6];
                x7 = B[c][i + 7];
                B[c][i + 4] = x0;
                B[c][i + 5] = x1;
                B[c][i + 6] = x2;
                B[c][i + 7] = x3;
                B[c + 4][i + 0] = x4;
                B[c + 4][i + 1] = x5;
                B[c + 4][i + 2] = x6;
                B[c + 4][i + 3] = x7;
            }
            for (int r = i + 4; r < i + 8; ++r) {
                x4 = A[r][j + 4];
                x5 = A[r][j + 5];
                x6 = A[r][j + 6];
                x7 = A[r][j + 7];
                B[j + 4][r] = x4;
                B[j + 5][r] = x5;
                B[j + 6][r] = x6;
                B[j + 7][r] = x7;
            }
        }
    }
}

/*
 * You can define additional transpose functions below. We've defined
 * a simple one below to help you get started.
 */

/*
 * trans - A simple baseline transpose function, not optimized for the cache.
 */
char trans_desc[] = "Simple row-wise scan transpose";
void trans(int M, int N, int A[N][M], int B[M][N])
{
    int i, j, tmp;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            tmp = A[i][j];
            B[j][i] = tmp;
        }
    }

}

/*
 * registerFunctions - This function registers your transpose
 *     functions with the driver.  At runtime, the driver will
 *     evaluate each of the registered functions and summarize their
 *     performance. This is a handy way to experiment with different
 *     transpose strategies.
 */
void registerFunctions()
{
    /* Register your solution function */
    registerTransFunction(transpose_submit, transpose_submit_desc);

    /* Register any additional transpose functions */
    registerTransFunction(trans, trans_desc);

}

/*
 * is_transpose - This helper function checks if B is the transpose of
 *     A. You can check the correctness of your transpose by calling
 *     it before returning from the transpose function.
 */
int is_transpose(int M, int N, int A[N][M], int B[M][N])
{
    int i, j;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; ++j) {
            if (A[i][j] != B[j][i]) {
                return 0;
            }
        }
    }
    return 1;
}
