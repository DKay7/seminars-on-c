#include <stdio.h>
#include <stddef.h>

int main() {
  int a[] = {1, 2, 3, 4};
  int *first = &a[0], *last = &a[3];
  
  ptrdiff_t diff = last - first;
  printf("%td\n", diff);
}




