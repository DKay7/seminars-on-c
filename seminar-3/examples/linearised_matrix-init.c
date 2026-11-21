#include <stdio.h>

int main() {
  int matrix[2][3] = {{1, 2, 3}, {4, 5, 6}};

  /* Memory:
    [   1,    2,    3,    4,    5,    6 ]
    |----matrix[0]----|----matrix[1]----|
  */

  printf("%zu %zu %zu", sizeof(matrix), sizeof(matrix[0]),
         sizeof(matrix[0][0]));

  int a[][2] = {{1, 2}, {3}};    // OK: int a[2][2]
  int b[][3] = {{1}};            // OK: int b[1][3]
  int c[][2][3] = {{{1, 2, 3}}}; // OK: int c[1][2][3]

  int d[2][] = {{1, 2}, {3, 4}}; // CE
  int e[][] = {{1, 2}, {3, 4}};  // CE
  int f[][][3] = {{{1, 2, 3}}};  // CE

  int g[][2]; // CE
}
