#include "operations.h"

int sum(int *n, int size) {
  int result = 0;
  for (int i = 0; i < size; i++) {
    result += n[i];
  }

  return result;
}

int sub(int *n, int size) {
  return 0;
}

int mult(int *n, int size) {
  return 0;
}
