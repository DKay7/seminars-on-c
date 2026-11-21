
#include <stdio.h>
#include <string.h>

enum {
  ArraySize = 10,
};

int main() {
  int n = 10;
  int vla_array[n]; // VLA!

  #define size 10
  int array[size];  // NOT vla
  
  int enum_array[ArraySize]; // NOT vla

  n = 15;
  printf("VLA = %zu", sizeof(vla_array) / sizeof(vla_array[0]));
}


void clear_matrix(int rows, int cols, int (*m)[cols]) {
  for (int row_idx = 0; row_idx < rows; ++row_idx) {
    for (int col_idx = 0; col_idx < cols; ++col_idx) {
      m[row_idx][col_idx] = 0;
    }
  }
  
  // linerizes matrix allows us to:
  memset(m, 0, rows * cols);
}


