

#include <stdio.h>


void foo(int a[4]);

int main() {

  int a[4] = {1, 2, 3, 4};
  int *pa = a;

  printf("In main: sizeof(a) = %zu\n", sizeof(a));
  
  foo(a);
}

void foo(int a[4]) {
  printf("In foo: sizeof(a) = %zu\n", sizeof(a));
}


