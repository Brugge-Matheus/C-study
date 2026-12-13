#include "books.h"
#include <errno.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PATH_B "data/books.bin"

typedef enum {
  F_TITLE,
  F_AUTHOR,
  F_YEAR,
  F_CODE,
  F_UNKNOWN
} FieldId;

static int validate_fields(Book *b, const char k[], const char v[], ClearBook cl);
static int book_exists(const char *code);
static FieldId field_id(const char *key);
static int save_book(Book *b, ClearBook cl);

int create_book(char *params[MAX_LEN_B][TAM_SIZE_B], ClearBook cl) {
  Book *b = calloc(1, sizeof *b);
  if (!b) { perror("calloc"); return -1; }

  for (int i = 0; i < MAX_LEN_B && params[i][0] != NULL; i++) {
   int err = validate_fields(b, params[i][0], params[i][1], cl);
    if (err != 0) goto err;
  }

  if(save_book(b, cl) != 0) goto err;

  free(b);
  return 0;
err:
  free(b);
  return -1;
}

static FieldId field_id(const char *key)
{
  if (strcmp(key, "title") == 0) return F_TITLE;
  if (strcmp(key, "author") == 0) return F_AUTHOR;
  if (strcmp(key, "code") == 0) return F_CODE;
  if (strcmp(key, "year") == 0) return F_YEAR;
  return F_UNKNOWN;
}

int validate_fields(Book *b, const char k[], const char v[], ClearBook cl)
{
  switch (field_id(k)) {
  case F_TITLE:
    if (strlen(v) >= sizeof b->title) {
      fprintf(stderr, "The title field exceeds the character limit\n");
      return -1;
    }
    strcpy(b->title, v);
    break;
  case F_AUTHOR:
    if (strlen(v) >= sizeof b->author) {
      fprintf(stderr, "The author field exceeds the character limit\n");
      return -1;
    }
    strcpy(b->author, v);
    break;
  case F_CODE: {
    if (strlen(v) >= sizeof b->code) {
      fprintf(stderr, "The Code field exceeds the character limit\n");
      return -1;
    }
    if (cl == B_NOT_CLEAR) {
      int bk = book_exists(v);
      if (bk < 0) { return -1;}
      if (bk > 0) { fprintf(stderr, "Already exists book with code %s\n", v); return -1; }
    }
    strcpy(b->code, v);
    break;
    }
  case F_YEAR: {
    if (strlen(v) >= sizeof b->year) {
        fprintf(stderr, "The Year field exceeds the character limit\n");
        return -1;
    }
    strcpy(b->year, v);
    break;
  }
  default:
    fprintf(stderr, "Unrecognized key: %s\n", k);
    return -1;
  }

  return 0;
}

static int book_exists(const char *code)
{
  FILE *f = fopen(PATH_B, "rb");
  if (!f) {
    if (errno == ENOENT) return 0;
    perror("fopen");
    return -1;
  }

  Book b;
  int found = 0;
  while(fread(&b, sizeof b, 1, f) == 1)
  {
    if (strcmp(code, b.code) == 0) {
      found = 1;
      break;
    }
  }

  if (!found && ferror(f)) {
    perror("fread");
    fclose(f);
    return -1;
  }

  fclose(f);
  return found;
}

static int save_book(Book *b, ClearBook cl)
{
  FILE *f = fopen(PATH_B, cl == B_CLEAR ? "wb" : "ab");
  if (!f) { perror("fopen"); return -1; }

  size_t n = fwrite(b, sizeof *b, 1, f);
  if (n != 1) {
    perror("fwrite");
    fclose(f);
    return -1;
  }

  if(fclose(f) != 0) { perror("fclose"); return -1; }

  return 0;
}

int list_books(void)
{
  FILE *f = fopen(PATH_B, "rb");
  if (!f) { perror("fopen"); return -1; }

  Book b;

  int i = 0;
  while(fread(&b, sizeof b, 1, f) == 1) {
    printf("Title: %s | Author: %s | Year: %s | Code: %s\n", b.title, b.author, b.year, b.code);
    i++;
  }

  if (i < 1) printf("No books registered\n");
  else printf("Founded %d Books\n", i);

  fclose(f);

  return 0;
}

int search_book(const char *code)
{
  if (strlen(code) >= TEXT_LEN_B) {
    fprintf(stderr, "Key search code is too long\n");
    return -1;
  }

  FILE *f = fopen(PATH_B, "rb");
  if (!f) { perror("fopen"); return -1; }

  Book b;

  int i = 0;
  while(fread(&b, sizeof b, 1, f) == 1) {
    if (strcmp(code, b.code) == 0) {
      printf("Title: %s | Author: %s | Year: %s | Code: %s\n", b.title, b.author, b.year, b.code);
      i++;
    }
  }

  if (i < 1) printf("Not founded Books for key %s\n", code);
  else printf("Founded %d Books for key %s\n", i, code);

  fclose(f);

  return i;
}
