#include <stdint.h>

struct S {
  int x;
  float y;
};

void example(void) {
  int x = 42;

  // ok, types are aliased
  int *p1 = &x;
  int a = *p1; // OK

  const int *p2 = &x;
  int b = *p2; // OK

  unsigned int *p3 = (unsigned int *)&x;
  unsigned int c = *p3; // OK

  // char is always ok
  char *p4 = (char *)&x;
  char d = *p4; // OK

  unsigned char *p5 = (unsigned char *)&x;
  unsigned char e = *p5; // OK

  // unaliased types
  float *p6 = (float *)&x;
  float f = *p6; // UB

  short *p7 = (short *)&x;
  short g = *p7; // UB

  // unaliased through void *
  void *p8 = &x;
  int h = *(int *)p8;     // OK
  float i = *(float *)p8; // UB

  struct S s = {10, 3.14f};

  int *p9 = &s.x;
  int j = *p9; // OK

  float *p10 = &s.y;
  float k = *p10; // OK

  int *p11 = (int *)&s;
  int l = *p11; // OK, first field

  float *p12 = (float *)&s.x;
  float m = *p12; // UB
}
