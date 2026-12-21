#include <stdio.h>

void print_bits(unsigned char n)
{
  for(int i = 7; i >= 0; i--) {
    printf("%d", (n >> i) & 1);
  }
  printf("\n");
}

int main(void)
{
  unsigned char a = 12;
  unsigned char b = 5;

  printf("\na = "); // 00001100
  print_bits(a);

  printf("\nb = "); // 00000101
  print_bits(b);

  printf("\n a & b "); // 00000100
  print_bits(a & b); // AND (E) Ambos os lados devem bater com a condição

  printf("\n a | b "); // 00001101
  print_bits(a | b); // OR (OU) Ao menos um dos lados deve bater com a condição

  printf("\n a ^ b "); // 00001001
  print_bits(a ^ b); // XOR (Ou exclusivo) apenas um dos lados deve bater com a condição

  printf("\n ~a "); // 11110011
  print_bits(~a); // Flipa todos os bits (0 -> 1 && 1 -> 0)
  printf("\n ~b "); // 11111010
  print_bits(~b);

  printf("\n a >> 1 "); // 00000110
  print_bits(a >> 1); // Right shift pad (Desloca um bit para direita)

  printf("\n a << 1 "); // 00011000
  print_bits(a << 1); // Left shift pad (Desloca um bit para esquerda)
}
