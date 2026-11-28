#include <stdio.h>
#include <stdlib.h>
#include <time.h>

double **create_matrix(size_t rows, size_t cols);
void free_matrix(double **matrix, size_t rows);
void multiply_naive(size_t rows, size_t inner, size_t cols,
                    double **a, double **b, double **c);
void multiply_transposed(size_t rows, size_t inner, size_t cols,
                         double **a, double **b, double **c,
                         double **b_transposed);

int main(void) {
  enum { Rows = 1768, Inner = 1768, Cols = 1768 };
  double **a = create_matrix(Rows, Inner);
  double **b = create_matrix(Inner, Cols);
  double **naive = create_matrix(Rows, Cols);
  double **transposed = create_matrix(Rows, Cols);
  double **b_transposed = create_matrix(Cols, Inner);

  if (!a || !b || !naive || !transposed || !b_transposed) {
    fprintf(stderr, "Cannot allocate matrices\n");
    free_matrix(a, Rows);
    free_matrix(b, Inner);
    free_matrix(naive, Rows);
    free_matrix(transposed, Rows);
    free_matrix(b_transposed, Cols);
    return EXIT_FAILURE;
  }

  for (size_t i = 0; i < Rows; ++i) {
    for (size_t k = 0; k < Inner; ++k) {
      a[i][k] = (double)((i + k) % 10);
    }
  }
  for (size_t k = 0; k < Inner; ++k) {
    for (size_t j = 0; j < Cols; ++j) {
      b[k][j] = (double)((k + j) % 10);
    }
  }

  clock_t start = clock();
  multiply_naive(Rows, Inner, Cols, a, b, naive);
  clock_t end = clock();
  printf("Naive: %.6f seconds\n", (double)(end - start) / CLOCKS_PER_SEC);

  start = clock();
  multiply_transposed(Rows, Inner, Cols, a, b, transposed, b_transposed);
  end = clock();
  printf("Transposed (including transpose): %.6f seconds\n",
         (double)(end - start) / CLOCKS_PER_SEC);


  free_matrix(a, Rows);
  free_matrix(b, Inner);
  free_matrix(naive, Rows);
  free_matrix(transposed, Rows);
  free_matrix(b_transposed, Cols);

  return 0;
}

double **create_matrix(size_t rows, size_t cols) {
  double **matrix = malloc(rows * sizeof(*matrix));
  if (!matrix) {
    return NULL;
  }

  for (size_t i = 0; i < rows; ++i) {
    matrix[i] = malloc(cols * sizeof(*matrix[i]));
    if (!matrix[i]) {
      for (size_t j = 0; j < i; ++j) {
        free(matrix[j]);
      }
      free(matrix);
      return NULL;
    }
  }
  return matrix;
}

void free_matrix(double **matrix, size_t rows) {
  if (!matrix) {
    return;
  }
  for (size_t i = 0; i < rows; ++i) {
    free(matrix[i]);
  }
  free(matrix);
}

// A: rows x inner, B: inner x cols, C: rows x cols.
void multiply_naive(size_t rows, size_t inner, size_t cols,
                    double **a, double **b, double **c) {
  for (size_t i = 0; i < rows; ++i) {
    for (size_t j = 0; j < cols; ++j) {
      double sum = 0;
      for (size_t k = 0; k < inner; ++k) {
        sum += a[i][k] * b[k][j];
      }
      c[i][j] = sum;
    }
  }
}

// The caller supplies storage for the transposed matrix: cols x inner.
void multiply_transposed(size_t rows, size_t inner, size_t cols,
                         double **a, double **b, double **c, double **b_transposed) {
  for (size_t k = 0; k < inner; ++k) {
    for (size_t j = 0; j < cols; ++j) {
      b_transposed[j][k] = b[k][j];
    }
  }

  for (size_t i = 0; i < rows; ++i) {
    for (size_t j = 0; j < cols; ++j) {
      double sum = 0;
      for (size_t k = 0; k < inner; ++k) {
        // Both rows are read sequentially in memory.
        sum += a[i][k] * b_transposed[j][k];
      }
      c[i][j] = sum;
    }
  }
}
