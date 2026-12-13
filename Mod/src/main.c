#include <stdio.h>
#include "operations.h"

int main(void) {
  int n[] = {1, 2, 3};
  int n_size = sizeof n / sizeof n[0];
  int n_sum = sum(n, n_size);

  printf("A soma dos números:\n");
  for (int i = 0; i < n_size; i++) {
    printf("%d\n", n[i]);
  }

  printf("É: %d\n", n_sum);

  return 0;
} 
