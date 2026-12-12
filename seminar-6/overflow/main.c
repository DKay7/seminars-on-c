// copyright: https://github.com/AndreyVV-100/HSE-C-seminars
//
// RUN: setarch $(uname -m) -R ./overflow < /dev/null
// RUN: printf "AAAAAAAAAAAAAAAA\xe2\x51\x55\x55\x55\x55" | setarch $(uname -m) -R ./overflow
// in gdb: 
//  r < <(printf "AAAAAAAAAAAAAAAA\xe2\x51\x55\x55\x55\x55")
//  info frame

#include <stdio.h>
#include <stdlib.h>

void vuln(void) {
  char line[8];
  scanf("%s", line);
  puts("vuln: scanf done");
}

void magic(void) {
  puts("magic: you will never see this line in a normal run");
  exit(0);
}

int main(void) {
  printf("magic is at %p\n", (void *)magic);
  vuln();
  puts("main: back from vuln");
  return 0;
}
