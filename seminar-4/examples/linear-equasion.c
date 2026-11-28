#include <assert.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>

void input_data(double *, double *);
double solve(double, double);
void print_result(double res);
bool is_zero(double num);
void clear_stdin(void);

int main(void) {
  double a = 0, b = 0;
  input_data(&a, &b);
  double result = solve(a, b);
  printf("%lf\n", result);
}

void input_data(double *a, double *b) {
  assert(a != NULL);
  assert(b != NULL);

  printf("This is linear equasion solver\n"
         "It could solve equasions a*x + b = 0\n"
         "Input 'a' and 'b' coefs\n");

  int result = 0;

  do {
    result = scanf("%lf%lf", a, b);

    if (result != 2) {
      printf("Wrong input. Try again\n");
      clear_stdin();
      result = 0;
    }

  } while (result != 2);
}

double solve(double a, double b) {
  assert(!isnan(a));
  assert(!isnan(b));

  if (is_zero(a))
    printf("Warning! Division by zero\n");

  return -b / a;
}

void print_result(double root) { printf("x = %.3lf", root); }

bool is_zero(double num) {
  const double eps = 1e-5;
  return fabs(num) < eps;
}

void clear_stdin(void) {
  int res = 0;
  do {
    res = getchar();
  } while (res != EOF && res != '\n');
}
