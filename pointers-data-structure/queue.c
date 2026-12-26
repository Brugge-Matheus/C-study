#include <stdio.h>
#include <stdlib.h>

typedef struct Queue {
  int value;
  struct Queue* next;
}Queue;

void enqueue(Queue** start, Queue** end, int value)
{
  Queue *new_item = malloc(sizeof *new_item);
  new_item->value = value;
  new_item->next = NULL;

  if (*end != NULL) (*end)->next = new_item;
  *end = new_item;

  if (*start == NULL) *start = new_item;
}

void dequeue(Queue** start, Queue** end)
{
  if (*start == NULL) return;

  Queue *old_start = *start;
  *start = old_start->next;

  if (*start == NULL) *end = NULL;

  free(old_start);
}

void print_queue(Queue *start)
{
  printf("Start -> ");
  while (start != NULL) {
    printf("%d -> ", start->value);
    start = start->next;
  }

  printf("NULL\n");
}

int main(void)
{
  Queue *start = NULL;
  Queue *end = NULL;
  enqueue(&start, &end, 10);
  enqueue(&start, &end, 20);
  enqueue(&start, &end, 30);
  enqueue(&start, &end, 40);
  enqueue(&start, &end, 50);

  print_queue(start);

  dequeue(&start, &end);

  print_queue(start);
}
