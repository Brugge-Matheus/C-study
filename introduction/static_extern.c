
#include <stdio.h>
int count(int num);
int static_count(int num);

int main(void) {
  int num = 10;

  int n_count = count(num);
  int n_count_2 = count(num);
  int n_count_3 = count(num);

  int n_static_count = static_count(num);
  int n_static_count_2 = static_count(num);
  int n_static_count_3 = static_count(num);

  printf("Count sem static: %d, %d, %d\n", n_count, n_count_2, n_count_2);
  printf("Count com static: %d, %d, %d\n", n_static_count, n_static_count_2, n_static_count_3);
}

int count(int num) {
  int num_2 = 0;
  num_2 += num;

  return num_2;
}

int static_count(int num) {
  static int num_2 = 0;
  num_2 += num;

  return num_2;
}
