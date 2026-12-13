#include <stddef.h>
#include <stdio.h>
#include <stdint.h>

int main() {
  uint8_t a = 0xF0;
  uint8_t b = 0b11110000;
  uint8_t c = 240;

  printf( "%i | %i | %i\n", a, b, c);

  static int i = 10;
  while (i >= 3) {
    printf("%i\n", i);
    i--;
  }

  printf("\n-------------\n\n");
 
  static int j;
  static float arr_f[] = {1.25, 3.14, 2.50, 3.30};
  do {
    printf("Item: %d - Valor: %.2f\n", j + 1, arr_f[j]);
    j++;
  } while(j < sizeof arr_f / sizeof arr_f[0] && arr_f[0] != 1.25);

  printf("\n-------------\n\n");

  for (size_t i = 0; i < sizeof arr_f / sizeof arr_f[0] && arr_f[0] != 1.25; i++) {
    printf("Item: %zu - Valor: %.2f\n", i + 1, arr_f[i]);
  }

  return 0;
}
