#include <stdio.h>
#include <stdint.h>

#define SIZE 100

int main() {
  int value_1 = 10;
  int *value_2 = &value_1;
  float value_3 = 2.123456789101112;
  double value_4 = 2.12345678910111213;

  int8_t signed_integer = -127; // 0 1 256 -> 256/2 -> -127 a 127
  uint8_t unsiged_integer = 255; // 0 1 256 -> 256/1 -> 0 a 255

  unsigned int u_int = 2000;
  short int s_int = 20000;
  long int l_int = 2000000000000000000;

  printf("%i e %d \n", value_1, *value_2);
  printf("%.15f \n", value_3);
  printf("%.17f \n", value_4);

  printf("inteiro signed %i e inteiro unsigned %u\n", signed_integer, unsiged_integer);
  printf("Long integer %ld\n", l_int);

  char name[50];
  printf("Digite seu Nome: ");
  scanf("%49s", name);

  int age;
  printf("Digite a sua idade (em anos): ");
  scanf("%i", &age);

  printf("Seu nome é %s\n", name);
  printf("Sua idade é %i\n", age);

  printf("\n\n %s %c\n", name, name[0]);
  printf("\n\n %p %p\n", &name, &name[0]);

  return 0;
}
