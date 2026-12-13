#ifndef BOOKS_H
#define BOOKS_H

#include <stddef.h>

#define MAX_LEN_B 4
#define TAM_SIZE_B 2
#define TEXT_LEN_B 100

typedef struct {
  char title[TEXT_LEN_B];
  char author[TEXT_LEN_B];
  char year[TEXT_LEN_B];
  char code[TEXT_LEN_B];
} Book;

typedef enum {
  B_NOT_CLEAR,
  B_CLEAR
} ClearBook;

int create_book(char *params[MAX_LEN_B][TAM_SIZE_B], ClearBook cl);
int list_books(void);
int search_book(const char *code);

#endif
