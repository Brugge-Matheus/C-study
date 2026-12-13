#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Book
{
  char *title;
  int pages;
};

struct Book *create_book(char *title, int pages) { 
  struct Book *b = malloc(sizeof(struct Book));
  if (b == NULL) { return NULL; }

  b->title = malloc( strlen(title) + 1);
  if (b->title == NULL) {
    free((*b).title);
    free(b);
    return NULL;
  }

  strcpy(b->title, title);
  b->pages = pages;

  return b;
}

void show_book(struct Book *b) {
  printf("Livro: %s | Páginas: %d\n", b->title, b->pages);
}

void free_book(struct Book *b) {
  free(b->title);
  free(b);
}

int main(void) {
  char tmp_t[100];
  int tmp_p;

  printf("Digite o nome do livro:\n");
  fgets(tmp_t, sizeof tmp_t, stdin);
  printf("Digite o número de páginas:\n");
  scanf("%d", &tmp_p);

  struct Book *b = create_book(tmp_t, tmp_p);
  if (b == NULL) { 
    perror("malloc");
    return 1;
  }

  show_book(b);

  free_book(b);

  return 0;
}


