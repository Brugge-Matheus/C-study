#include <stdio.h>
#include <stdlib.h>

int main(void) {
  int size;
  printf("Digite quantos números vc quer na lista: \n");
  if (scanf("%d", &size) != 1 || size <= 0) {
    printf("\nValor inválido.\n\n");
    return 1;
  }

  int *ve = malloc((size_t)size * sizeof *ve);
  if (ve == NULL) {
    printf("\nMEMORY ERROR...\n\n");
    return 1;
  }

  long sum = 0;
  for (int i = 0; i < size; i++) {
    ve[i] = i + 1;
    sum += ve[i];
  }

  double avg = (double)sum / size;
  printf("A média dos valores enviados é: %.2f\n", avg);

  int n_size = size * 2;
  int *tmp = realloc(ve, (size_t)n_size * sizeof *ve);
  if (tmp == NULL) {
    printf("\nMEMORY ERROR...\n\n");
    free(ve);
    return 1;
  }
  ve = tmp;

  for (int i = size; i < n_size; i++) {
    ve[i] = 2 * ve[i - size];
  }

  printf("\nVetor final\n");
  for (int i = 0; i < n_size; i++) {
    printf("ve[%d]: %d\n", i, ve[i]);
  }

  free(ve);
  ve = NULL;
  return 0;
}
