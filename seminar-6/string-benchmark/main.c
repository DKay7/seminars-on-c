#include "string-functions.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SOFT_ASSERT(cond, msg, ret)                                            \
  do {                                                                         \
    if (!(cond)) {                                                             \
      fprintf(stderr, "%s\n", (msg));                                          \
      return (ret);                                                            \
    }                                                                          \
  } while (0)

enum {
  MAX_LENGTH = 4096,
  MAX_STRLEN_LENGTH = 10000,
  BYTES_PER_RUN = 64 * 1024 * 1024
};
enum { LENGTH, COMPARE_EQUAL, COMPARE_LAST, COPY, OPERATION_COUNT };

struct timing {
  double own;
  double system;
};

typedef int (*compare_fn)(const char *, const char *);
typedef char *(*copy_fn)(char *, const char *);
typedef size_t (*length_fn)(const char *);

static double ns_per_call(clock_t start, clock_t end, size_t iterations) {
  if (start == (clock_t)-1 || end == (clock_t)-1)
    return -1.0;

  return ((double)end - (double)start) * 1e9 / CLOCKS_PER_SEC / iterations;
}

static double time_compare(compare_fn compare, const char *lhs, const char *rhs,
                           size_t iterations) {
  compare_fn volatile call = compare;
  clock_t start = clock();
  for (size_t i = 0; i < iterations; ++i)
    call(lhs, rhs);

  return ns_per_call(start, clock(), iterations);
}

static double time_copy(copy_fn copy, char *dest, const char *src,
                        size_t iterations) {
  copy_fn volatile call = copy;
  clock_t start = clock();
  for (size_t i = 0; i < iterations; ++i)
    call(dest, src);

  return ns_per_call(start, clock(), iterations);
}

static double time_length(length_fn length, const char *str,
                          size_t iterations) {
  length_fn volatile call = length;
  clock_t start = clock();
  for (size_t i = 0; i < iterations; ++i)
    call(str);

  return ns_per_call(start, clock(), iterations);
}

static struct timing measure_length(const char *src, size_t iterations) {
  struct timing timing;
  timing.own = time_length(my_strlen, src, iterations);
  timing.system = time_length(strlen, src, iterations);
  return timing;
}

static void print_header(void) {
  printf("%-20s %7s %14s %16s\n", "Operation", "Length", "Own (ns/call)",
         "System (ns/call)");
}

static int print_result(const char *operation, size_t length,
                        struct timing timing) {
  SOFT_ASSERT(timing.own >= 0 && timing.system >= 0,
              "Could not measure process CPU time", EXIT_FAILURE);
  printf("%-20s %7zu %14.2f %16.2f\n", operation, length, timing.own,
         timing.system);
  return EXIT_SUCCESS;
}

static int benchmark_strlen(int count, char *const lengths[]) {
  char src[MAX_STRLEN_LENGTH + 1];
  print_header();

  for (int i = 0; i < count; ++i) {
    char *end;
    long length = strtol(lengths[i], &end, 10);
    SOFT_ASSERT(end != lengths[i] && *end == '\0' && length >= 0 &&
                    length <= MAX_STRLEN_LENGTH,
                "Expected a string length from 0 to 10000", EXIT_FAILURE);

    size_t size = (size_t)length;
    memset(src, 'a', size);
    src[size] = '\0';
    struct timing timing = measure_length(src, BYTES_PER_RUN / (size + 1));
    if (print_result("strlen", size, timing) != EXIT_SUCCESS)
      return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}

int main(int argc, char **argv) {
  if (argc > 1) {
    SOFT_ASSERT(argc > 2 && strcmp(argv[1], "--strlen") == 0,
                "Usage: string-benchmark [--strlen LENGTH ...]", EXIT_FAILURE);
    return benchmark_strlen(argc - 2, argv + 2);
  }

  const size_t lengths[] = {16, 256, MAX_LENGTH};
  enum { LENGTH_COUNT = sizeof(lengths) / sizeof(*lengths) };
  const char *const operations[OPERATION_COUNT] = {
      [LENGTH] = "strlen",
      [COMPARE_EQUAL] = "strcmp (equal)",
      [COMPARE_LAST] = "strcmp (last byte)",
      [COPY] = "strcpy",
  };
  struct timing results[LENGTH_COUNT][OPERATION_COUNT];
  char src[MAX_LENGTH + 1];
  char other[MAX_LENGTH + 1];
  char dest[MAX_LENGTH + 1];

  for (size_t i = 0; i < LENGTH_COUNT; ++i) {
    size_t length = lengths[i];
    SOFT_ASSERT(length > 0 && length < sizeof(src), "Invalid string length",
                EXIT_FAILURE);

    size_t iterations = BYTES_PER_RUN / (length + 1);
    memset(src, 'a', length);
    src[length] = '\0';
    memcpy(other, src, length + 1);

    struct timing *timings = results[i];
    timings[COMPARE_EQUAL].own = time_compare(my_strcmp, src, other, iterations);
    timings[COMPARE_EQUAL].system = time_compare(strcmp, src, other, iterations);

    other[length - 1] = 'b';
    timings[COMPARE_LAST].own = time_compare(my_strcmp, src, other, iterations);
    timings[COMPARE_LAST].system = time_compare(strcmp, src, other, iterations);

    timings[COPY].own = time_copy(my_strcpy, dest, src, iterations);
    timings[COPY].system = time_copy(strcpy, dest, src, iterations);

    timings[LENGTH] = measure_length(src, iterations);
  }

  print_header();

  for (size_t operation = 0; operation < OPERATION_COUNT; ++operation) {
    for (size_t i = 0; i < LENGTH_COUNT; ++i) {
      if (print_result(operations[operation], lengths[i], results[i][operation]) !=
          EXIT_SUCCESS)
        return EXIT_FAILURE;
    }
  }

  return EXIT_SUCCESS;
}
