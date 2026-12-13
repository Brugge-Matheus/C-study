#include <stdint.h>

int sum(int a, int b);

int main(void) {
  int val_1 = 100;
  int val_2 = 100;

  int sum_result = sum(val_1, val_2);

  char complete_name[100];
  char *new_name = "Hello, World!";
  char names[][100] = {"Matheus", "Sarah", "Carlos", "Teste"};

  return 0;
}

int sum(int a, int b) {
  a += 1;
  b += 1;

  return a + b;
}
