#include <stdio.h>

#define SOFT_ASSERT(condition, ret_value)                                      \
  do {                                                                         \
    if (!(condition)) {                                                        \
      fprintf(stderr, "Soft assert [%s] failed on %s:%d", #condition,          \
              __FILE__, __LINE__);                                             \
      return (ret_value);                                                      \
    }                                                                          \
  } while (0);
