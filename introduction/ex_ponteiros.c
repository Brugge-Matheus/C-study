#include <stdio.h>
#include <stdlib.h>

int* get_nums(int *arr_size);

int main(void) {
  int arr_size = 5;
  int* nums = get_nums(&arr_size);
  if (nums == NULL) { return 1; }
  int nums_sum;

  printf("\nNúmeros Digitados: \n");
  for (size_t i = 0; i < arr_size; i++) {
    nums_sum += nums[i];
    printf("%i\n", nums[i]);
  }

  printf("\nSoma de todos os valores da lista: %d\n", nums_sum);

  free(nums);

  return 0;
}

int* get_nums(int *arr_size) {

  int* nums = malloc(*arr_size * sizeof(int));

  if (nums == NULL) { return NULL; }

  for (size_t i = 0; i < *arr_size; i++) {
    if (i != 0) {
      printf("Digite 5 números inteiros: ultimo digitado (%d) \n", nums[i - 1]);
    } else {
      printf("Digite 5 números inteiros: \n");
    }
    scanf("%d", &nums[i]);
  }

  return nums;
}
