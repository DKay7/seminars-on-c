#include "string-functions.h"
#include <stddef.h>
#include <stdio.h>

size_t my_strlen(const char *str) {
  const char *str_ptr = str;
  while (*str_ptr != 0)
    ++str_ptr;

  return (size_t)(str_ptr - str);
}

int my_strcmp(const char *lhs, const char *rhs) {
  while (*lhs == *rhs && *lhs != '\0') {
    ++lhs;
    ++rhs;
  }

  return (unsigned char)*lhs - (unsigned char)*rhs;
}

char *my_strcpy(char *dest, const char *src) {

  // copy pointer to prevent changing dest since we must
  // return pointer to dest
  char *dest_ptr = dest;

  while (*src != '\0') { // same as *str != 0
    *dest_ptr = *src;
    dest_ptr++;
    src++;
  }
  *dest_ptr = '\0';

  return dest;
}
