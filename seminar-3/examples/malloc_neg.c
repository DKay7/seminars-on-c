#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main() {
  char *data = (char*)calloc(10, sizeof(char));
  
  uint64_t hidden_data_size = data[-8];

  printf("%lu\n", hidden_data_size);
}


