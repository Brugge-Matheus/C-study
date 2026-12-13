#include "books.h"

int main(void) {
  char *params[MAX_LEN_B][TAM_SIZE_B] = {
    {"title", "Guerra dos Tronos"},
    {"author", "George R. R. Martin"},
    {"year", "1996"},
    {"code", "491218275872831"}
  };

  create_book(params, B_NOT_CLEAR);
  list_books();
  search_book("491218275872831");

  return 0;
}
