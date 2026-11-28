#include "../contest_input.h"

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

static void swap(void *left_object, void *right_object, size_t size);
static void sort3(int *first, int *second, int *third);

int main(void) {
  int first = 0;
  int second = 0;
  int third = 0;
  int num_inputed = scanf("%d %d %d", &first, &second, &third);

  if (num_inputed != 3) {
    fputs("Expected exactly three integers.\n", stderr);
    return EXIT_FAILURE;
  }

  sort3(&first, &second, &third);
  printf("%d %d %d\n", first, second, third);
  return EXIT_SUCCESS;
}

static void swap(void *left_object, void *right_object, size_t size) {
  if (left_object == NULL || right_object == NULL ||
      left_object == right_object || size == 0) {
    return;
  }

  unsigned char *first = left_object;
  unsigned char *second = right_object;
  for (size_t index = 0; index < size; ++index) {
    unsigned char saved = first[index];
    first[index] = second[index];
    second[index] = saved;
  }
}

static void sort3(int *first, int *second, int *third) {
  if (first == NULL || second == NULL || third == NULL || first == second ||
      first == third || second == third) {
    return;
  }
  if (*first > *second) {
    swap(first, second, sizeof(*first));
  }
  if (*second > *third) {
    swap(second, third, sizeof(*second));
  }
  if (*first > *second) {
    swap(first, second, sizeof(*first));
  }
}
