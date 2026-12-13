#include <stdio.h>
#include <stdlib.h>

typedef struct strc
{
  int a;
  int b;
  float c;
} example;

void print_struct(char *name, example v) {
  printf("%s {a=%d, b=%d, c=%f}\n", name, v.a, v.b, v.c);
}

example *create(int a, int b, float c) {
  example *new = malloc(sizeof(example));
  new->a = a;
  new->b = b;
  new->c = c;

  return new;
}

int main(void) {
  example *numbers = create(10, 20, 30.5);
  print_struct("Struct", *numbers);
}
