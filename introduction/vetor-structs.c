#include <stdio.h>

struct Produto {
  char name[50];
};

int main(void) {
  struct Produto products[3];

  for(int i = 0; i < 3; i++) {
    printf("Digite o nome do produto %d\n", i + 1);
    fgets(products[i].name, 50, stdin);
  }

  int size_arr = sizeof products / sizeof products[1];
  for (int i = 0; i < size_arr; i++) {
    printf("Produto %d: %s\n", i + 1, products[i].name);
  }
}
