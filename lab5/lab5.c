    #include <stdio.h>
    #include <stdlib.h>
    #include <time.h>

    #define M 8
    #define N 7

    void print_matrix(int A[M][N]) {
        for (int i = 0; i < M; i++) {
            for (int j = 0; j < N; j++) {
                printf("%4d", A[i][j]);
            }
            printf("\n");
        }
    }

    void fill_sorted(int A[M][N]) {
        for (int i = 0; i < M; i++) {
            for (int j = 0; j < N; j++) {
                A[i][j] = (M - i) * 10 + j;
            }
        }
    }

    void fill_random(int A[M][N]) {
        for (int i = 0; i < M; i++) {
            for (int j = 0; j < N; j++) {
                A[i][j] = rand() % 90 + 10;
            }
        }
    }

    void fill_reverse(int A[M][N]) {
        for (int i = 0; i < M; i++) {
            for (int j = 0; j < N; j++) {
                A[i][j] = (i + 1) * 10 + j;
            }
        }
    }

    void shaker_sort_column(int A[M][N], int col, long *comparisons, long *swaps) {
        int left = 0;
        int right = M - 1;
        int last_swap;

        while (left < right) {
            last_swap = left;
            for (int i = left; i < right; i++) {
                (*comparisons)++;
                if (A[i][col] < A[i + 1][col]) {
                    int tmp = A[i][col];
                    A[i][col] = A[i + 1][col];
                    A[i + 1][col] = tmp;
                    (*swaps)++;
                    last_swap = i;
                }
            }
            right = last_swap;

            if (left >= right) {
                break;
            }

            last_swap = right;
            for (int i = right; i > left; i--) {
                (*comparisons)++;
                if (A[i - 1][col] < A[i][col]) {
                    int tmp = A[i - 1][col];
                    A[i - 1][col] = A[i][col];
                    A[i][col] = tmp;
                    (*swaps)++;
                    last_swap = i;
                }
            }
            left = last_swap;
        }
    }

    void run_case(const char *title, void (*fill_fn)(int[M][N])) {
        int A[M][N];
        long comparisons = 0;
        long swaps = 0;

        fill_fn(A);

        printf("=== %s ===\n", title);
        printf("Before sorting:\n");
        print_matrix(A);

        for (int j = 0; j < N; j++) {
            shaker_sort_column(A, j, &comparisons, &swaps);
        }

        printf("After sorting (each column non-increasing):\n");
        print_matrix(A);
        printf("Comparisons: %ld, Swaps: %ld\n\n", comparisons, swaps);
    }

    int main(void) {
        srand((unsigned)time(NULL));

        run_case("Test Case 1: Already Sorted Columns (Non-Increasing)", fill_sorted);
        run_case("Test Case 2: Unsorted Columns (Random Numbers)", fill_random);
        run_case("Test Case 3: Reverse-Sorted Columns (Ascending)", fill_reverse);

        return 0;
    }