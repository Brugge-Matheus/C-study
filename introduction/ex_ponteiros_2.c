#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *replicar(char str, char qtd) {
  char *s = malloc(qtd + 1);
  memset(s, str, qtd);
  s[qtd] = 0;

  return s;
}

int main(void) {
  char *s = nullptr;

  for (int i = 0; i < 10; i++) {
    s = replicar('=', i);
    printf("[%s]\n", s);
    free(s);
  }

  return 0;
}
