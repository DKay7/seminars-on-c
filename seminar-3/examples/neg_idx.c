#include <stdio.h>

int main() {
  int a[] = {1, 2, 3, 4};
  int *second_ptr = &a[1];

  int first = second_ptr[-1];

  printf("%d\n", first);
}

