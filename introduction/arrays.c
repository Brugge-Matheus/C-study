#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
  int arr[5] = {1,2 ,3 ,4 ,5};
  int arr_2[] = {1, 3, 5};
  int arr_3[2] = {0};

  printf("Listando itens do array 2: \n");
  for (size_t i = 0; i < (sizeof(arr_2) / sizeof(arr_2[0])); i++) {

    printf("Índice %zu - Valor: %d\n", i, arr_2[i]);
  }

  printf("\n---------\n");

  char arr_c[] = "Hello, C!";
  char arr_c_2[2] = {'H', 'C'};

  char arr_cp[sizeof arr_c];
  memcpy(arr_cp, arr_c, sizeof arr_c);

  printf("Listando itens do array de chars copiado: \n");
  for (size_t i = 1; i <= (sizeof(arr_cp) / sizeof(arr_cp[0])); i++) {
    printf("Índice %zu - Valor: %c\n", i - 1, arr_cp[i - 1]);
  }

  int arr_multi[2][3] = {
    {1, 2, 3},
    {1, 2 ,3}
  };

  return 0;
}
