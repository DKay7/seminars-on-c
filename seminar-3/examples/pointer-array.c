

int main() {
  int x = 0, y = 1, z = 2;

  int *pointer_array[] = {&x, &y, &z};

  int first_row[2] = {1, 2};
  int second_row[2] = {3, 4};
  int third_row[2] = {5, 6};

  int *matrix[3] = {first_row, second_row, third_row};
  
  pointer_array[0];
  matrix[1][3];

  /* Memory:

  addr:  [ ???         |     ???     |    ???      ]
  value: [    0x71     |    0x123    |    0x92     ]
  name:  [--matrix[0]--|--matrix[1]--|--matrix[2]--]

            ...
  addr: [     0x71        |      0x75      ]
  value:[       1         |       2        ]
  name: [---first_row[0]--|---first_row[1]-]

            ...
  addr: [     0x123       |     0x127      ]
  value:[       3         |       4        ]
  name: [--second_row[0]--|--second_row[1]-]

                        ...
  addr: [     0x92        |      0x96      ]
  value [       5         |       6        ]
  name: [---third_row[0]--|---third_row[1]-]
  */
}
