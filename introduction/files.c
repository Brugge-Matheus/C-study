#include <errno.h>
#include <stdio.h>
#include <string.h>

int create_file(const char *path) {
  printf("\nCreating new file...\n");

  FILE *f  = fopen(path, "w");
  if (f == NULL) { perror("Impossible to creating file "); return 1; }

  fprintf(f, "%s %d\n", "Matheus", 21);
  fprintf(f, "%s %d\n", "Sarah", 21);

  if(fclose(f) != 0) { puts(strerror(errno)); return 1; };

  return 0;
}

int read_file(const char *path) {
  FILE *f = fopen(path, "r");
  char name[100];
  char row[100];
  int age;

  if (f == NULL) { perror("File"); return 1; }

  printf("\nReading data from file...\n");

  while (fgets(row, sizeof row, f) != NULL) {
    sscanf(row, "%[^\n0123456789] %d", name, &age);
    printf("\nNome: %s\t\tIdade: %d\n", name, age);
  }

  if (fclose(f) != 0) { puts(strerror(errno)); return 1; };

  return 0;
}

int main(void) {
  const char *path = "data.txt";

  int res = read_file(path);
  if (res != 1) { return res; }

  res = create_file(path);
  if (res != 0) { return res; }
  return read_file(path);
}
