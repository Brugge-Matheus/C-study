#include <stdio.h>
#include <string.h>

int change_and_sum(int *a, int *b) {
  printf("Endereço do ponteiro: %p | Valor do pointer %d\n", a, *a);

  return *a + *b;
}

int main(void) {
  int val1 = 25, val2 = 25;

  int result = change_and_sum(&val1, &val2);

  int a[3] = {1, 2, 3};
  char fruits[][30] = {"Banana", "Maca", "Laranja", "Pessego", "Kiwi"};
  int *p = a;

  printf("Endereço: %p | Valor: %d\n", p, *(p + 1));
  
  int arr_size = sizeof fruits / sizeof fruits[0];
  for(int i = 0; i < arr_size; i++) {
    printf("\nFruta: %s", fruits[i]);

    for (int j = 0; fruits[i][j] != '\0'; j++) {
      printf(" | %c ", fruits[i][j]);
    }
    printf("\n");
  }

  int v[] = {10, 20, 30, 40, 50};

  int sum = 0;
  int v_size = sizeof v / sizeof v[0];
  for(int *it = v; it < v + v_size; it++) {
    sum += *it;
  }

  char fruit_names[][30] = {"Banana", "Maca", "Laranja", "Pessego", "Kiwi"};
  char (*fruits_p)[30] = fruit_names;
  int fruits_name_size = sizeof(fruit_names) / sizeof(fruit_names[0]);

  for (int i = 0; i < fruits_name_size; i++) {
    printf("%s\n", *(fruits_p + i));
    printf("%s\n", fruits_p[i]);
  }

  char text[] = "Matheus";
  char *text2 = "Matheus";
  text2 = "Brugge";

  for (int i = 0; i < strlen(text); i++) {
    printf("%c\n", text[i]);
  }

  printf("\n--------\n");

  for (int i = 0; i < strlen(text2); i++) {
      printf("%c\n", text2[i]);
      printf("%c\n", *(text2 + i));
  }
}
