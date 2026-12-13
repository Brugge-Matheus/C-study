#include <stddef.h>
#include <stdio.h>

int main(void) {
  int matriz[3][2] = {
    {1, 2},
    {3,2},
    {5,6}
  }; 

  int first_layer = sizeof matriz / sizeof matriz[0];
  int deep_layer = sizeof matriz[0] / sizeof matriz[0][0];

  for (size_t i = 0; i < first_layer; i++) {
    for (size_t j = 0; j < deep_layer; j++) {
      printf("%zu | %d\n", i, matriz[i][j]);
    }

    printf("\n");
  }

  return 0;
}
