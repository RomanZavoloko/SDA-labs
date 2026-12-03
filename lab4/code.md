\#include <stdio.h>

\#include <math.h>



\#define M 8

\#define N 8

\#define EPS 1e-9



void print\_matrix(double A\[M]\[N]) {

&#x20;   printf("Matrix A\[%d]\[%d]:\\n", M, N);

&#x20;   for (int i = 0; i < M; i++) {

&#x20;       printf("Row %d: ", i + 1);

&#x20;       for (int j = 0; j < N; j++) {

&#x20;           printf("%6.2f ", A\[i]\[j]);

&#x20;       }

&#x20;       printf("\\n");

&#x20;   }

&#x20;   printf("\\n");

}



int binary\_search\_row\_alg2(double A\[M]\[N], int row, double x, int \*steps) {

&#x20;   int left = 0;

&#x20;   int right = N - 1;

&#x20;   int result = -1;

&#x20;   \*steps = 0;



&#x20;   while (left < right) {

&#x20;       int mid = left + (right - left) / 2;

&#x20;       (\*steps)++;

&#x20;       if (A\[row]\[mid] < x - EPS) {

&#x20;           left = mid + 1;

&#x20;       } else {

&#x20;           right = mid;

&#x20;       }

&#x20;   }



&#x20;   if (fabs(A\[row]\[left] - x) < EPS) {

&#x20;       result = left;

&#x20;   }



&#x20;   return result;

}



int main(void) {

&#x20;   double A\[M]\[N] = {

&#x20;       {-2.50,  0.25,  1.50,  2.50,  2.50,  2.50,  6.75,  9.50},

&#x20;       { 2.50,  2.50,  2.50,  3.10,  4.80,  5.20,  7.00,  8.40},

&#x20;       {-1.20,  0.00,  1.10,  3.30,  5.20,  5.20,  5.20,  9.50},

&#x20;       { 0.50,  1.25,  2.00,  3.75,  4.50,  6.10,  7.80,  9.50},

&#x20;       {-3.00, -1.50,  0.00,  1.50,  2.50,  3.50,  5.20,  6.20},

&#x20;       { 1.00,  2.10,  3.20,  4.30,  5.40,  6.50,  9.50,  9.50},

&#x20;       { 5.20,  5.20,  6.00,  6.80,  7.40,  8.10,  8.90, 10.20},

&#x20;       {-4.50, -2.00, -0.50,  0.75,  1.90,  2.50,  2.50,  3.00}

&#x20;   };



&#x20;   double x;

&#x20;   int exit\_code = 0;



&#x20;   printf("Enter real number X to search: ");

&#x20;   if (scanf("%lf", \&x) != 1) {

&#x20;       printf("Error: invalid input.\\n");

&#x20;       exit\_code = 1;

&#x20;   } else {

&#x20;       printf("\\nTarget X = %.2f\\n\\n", x);

&#x20;       print\_matrix(A);



&#x20;       printf("Search results (Binary Search Algorithm #2 - leftmost match):\\n");

&#x20;       for (int i = 0; i < M; i++) {

&#x20;           int steps = 0;

&#x20;           int col = binary\_search\_row\_alg2(A, i, x, \&steps);

&#x20;           if (col != -1) {

&#x20;               printf("Row %d: FOUND at coordinates (row %d, col %d) \[0-based: A\[%d]\[%d]], steps = %d\\n",

&#x20;                      i + 1, i + 1, col + 1, i, col, steps);

&#x20;           } else {

&#x20;               printf("Row %d: NOT FOUND, steps = %d\\n", i + 1, steps);

&#x20;           }

&#x20;       }

&#x20;   }



&#x20;   return exit\_code;

}

