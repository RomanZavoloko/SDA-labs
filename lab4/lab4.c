#include <stdio.h>
#include <math.h>

#define M 8
#define N 8
#define EPS 1e-9

void print_matrix(double A[M][N]) {
    printf("Matrix A[%d][%d]:\n", M, N);
    for (int i = 0; i < M; i++) {
        printf("Row %d: ", i + 1);
        for (int j = 0; j < N; j++) {
            printf("%6.2f ", A[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int binary_search_row_alg2(double A[M][N], int row, double x, int *steps) {
    int left = 0;
    int right = N - 1;
    int result = -1;
    *steps = 0;

    while (left < right) {
        int mid = left + (right - left) / 2;
        (*steps)++;
        if (A[row][mid] < x - EPS) {
            left = mid + 1;
        } else {
            right = mid;
        }
    }

    if (fabs(A[row][left] - x) < EPS) {
        result = left;
    }

    return result;
}

int main(void) {
    double A[M][N] = {
        {-2.50,  0.25,  1.50,  2.50,  2.50,  2.50,  6.75,  9.50},
        { 2.50,  2.50,  2.50,  3.10,  4.80,  5.20,  7.00,  8.40},
        {-1.20,  0.00,  1.10,  3.30,  5.20,  5.20,  5.20,  9.50},
        { 0.50,  1.25,  2.00,  3.75,  4.50,  6.10,  7.80,  9.50},
        {-3.00, -1.50,  0.00,  1.50,  2.50,  3.50,  5.20,  6.20},
        { 1.00,  2.10,  3.20,  4.30,  5.40,  6.50,  9.50,  9.50},
        { 5.20,  5.20,  6.00,  6.80,  7.40,  8.10,  8.90, 10.20},
        {-4.50, -2.00, -0.50,  0.75,  1.90,  2.50,  2.50,  3.00}
    };

    double x;
    int exit_code = 0;

    printf("Enter real number X to search: ");
    if (scanf("%lf", &x) != 1) {
        printf("Error: invalid input.\n");
        exit_code = 1;
    } else {
        printf("\nTarget X = %.2f\n\n", x);
        print_matrix(A);

        printf("Search results (Binary Search Algorithm #2 - leftmost match):\n");
        for (int i = 0; i < M; i++) {
            int steps = 0;
            int col = binary_search_row_alg2(A, i, x, &steps);
            if (col != -1) {
                printf("Row %d: FOUND at coordinates (row %d, col %d) [0-based: A[%d][%d]], steps = %d\n",
                       i + 1, i + 1, col + 1, i, col, steps);
            } else {
                printf("Row %d: NOT FOUND, steps = %d\n", i + 1, steps);
            }
        }
    }

    return exit_code;
}