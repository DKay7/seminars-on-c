

int* foo() {
  int value = 42;
  
  // value is alive here
  return &value;
}

int main() {
  int *dangling_pointer = foo();
  // value is DEAD here!
  int not_value = *dangling_pointer; // UB
}


