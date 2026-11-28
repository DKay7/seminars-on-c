#include <stdio.h>

void print_triangle(int height, int center_column);

int main(void) {
  const int top_height = 3;
  const int middle_height = 4;
  const int bottom_height = 5;
  const int center_column = bottom_height - 1;

  print_triangle(top_height, center_column);
  print_triangle(middle_height, center_column);
  print_triangle(bottom_height, center_column);

  printf("%*s|\n", center_column, "");
  return 0;
}

void print_triangle(int height, int center_column) {
  for (int row = 0; row < height; ++row) {
    const int spaces = center_column - row;
    const int stars = 2 * row + 1;

    for (int space = 0; space < spaces; ++space)
      printf(" ");

    for (int star = 0; star < stars; ++star)
      printf("*");

    printf("\n");
  }
}
