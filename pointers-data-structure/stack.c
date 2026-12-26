#include <stdio.h>
#include <stdlib.h>

typedef struct Stack {
  struct Stack* next;
  int value;
}Stack;

void push(Stack** top, int value)
{
  Stack *new_stack = malloc(sizeof *new_stack);

  new_stack->value = value;
  new_stack->next = *top;

  *top = new_stack;
}

void pop(Stack** top)
{
  if (*top == NULL) return;

  Stack *old_top = *top;
  *top = old_top->next;

  free(old_top);
}

void print_stack(Stack* st)
{
  printf("Top -> ");
  while (st != NULL) {
    printf("%d -> ", st->value);
    st = st->next;
  }

  printf("NULL\n");
}


int main(void)
{
  Stack *st = NULL;
  push(&st, 10);
  push(&st, 20);
  push(&st, 30);
  push(&st, 40);

  print_stack(st);

  pop(&st);

  print_stack(st);
}
