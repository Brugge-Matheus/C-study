#include <stdio.h>
#include <stdlib.h>

int main(void) {
  int v_size = 5;
  int *v = malloc(v_size * sizeof(int));
  int *v2 = (int *) malloc(v_size * sizeof(int));
  int *v3 = calloc(v_size, sizeof(int));

  if (v == NULL || v2 == NULL || v3 == NULL) {
    printf("\nERROR MEMORIA...\n\n");

    return 1;
  }

  printf("v1: %p | v2: %p | v3: %p\n", v, v2, v3);
  printf("v1: %d | v2: %d | v3: %d\n", *v, *v2, *v3);

  v_size = 10;
  int *tmp = realloc(v, v_size * sizeof(int));
  if (tmp == NULL) {
    printf("\nERROR MEMORIA...\n\n");
    free(v);

    return 1;
  }
  v = tmp;

  // for(int i = 0; i < v_size; i++) {
  //   printf("v[%d]: %d\n v2[%d]: %d\n v3[%d]: %d\n", i, v[i], i, v2[i], i, v3[i]);
  // }

  free(v);
  free(v2);
  free(v3);
  v = NULL;
  v2 = NULL;
  v3 = NULL;

  return 0;
}
