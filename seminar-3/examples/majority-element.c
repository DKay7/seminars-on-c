#include <stddef.h>
#include <stdio.h>

int find_majority(const int *array, size_t size);

int main(void) {
  const int array[] = {2, 1, 2, 3, 2, 2, 4, 2, 2};
  const size_t size = sizeof(array) / sizeof(array[0]);

  printf("Majority element: %d\n", find_majority(array, size));
  return 0;
}

int find_majority(const int *array, size_t size) {
  int candidate = 0;
  size_t votes = 0;

  for (size_t i = 0; i < size; ++i) {
    if (votes == 0) {
      candidate = array[i];
    }

    if (array[i] == candidate) {
      ++votes;
    } else {
      --votes;
    }
  }

  return candidate;
}
