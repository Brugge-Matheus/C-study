#include <stdio.h>
#include <stdlib.h>

int fatorial(int n);
int fibonacci(int n);

int main(void) {
  int n = 10;
  int res_fat = fatorial(n);
  int res_fib = fibonacci(n);

  printf("Fatorial de %d: %d\n", n , res_fat);
  printf("Fibonacci de %d: %d\n", n , res_fib);
  return EXIT_SUCCESS;
}

int fatorial(int n) {
  if (n <= 0) { return 1; }

  else return n * fatorial(n - 1);
}

int fibonacci(int n) {
  if (n == 0) { return 0; }
  if (n == 1) { return 1; }

  return fibonacci(n - 1) + fibonacci(n - 2);
}
