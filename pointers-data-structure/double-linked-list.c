#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
  struct Node* previous;
  int value;
  struct Node* next;
}Node;

void insert_at_start(Node** head, Node** tail, int value)
{
  Node *new_node = malloc(sizeof *new_node);
  new_node->value = value;
  new_node->previous = NULL;
  new_node->next = *head;

 if (*head != NULL) {
    (*head)->previous = new_node;
  } else {
    *tail = new_node;
  }

  *head = new_node;
}

void insert_at_end(Node** head, Node** tail, int value)
{
  Node *new_node = malloc(sizeof *new_node);
  new_node->value = value;
  new_node->next = NULL;
  new_node->previous = *tail;

  if (*tail != NULL) {
   (*tail)->next = new_node;
  } else {
    *head = new_node;
  }

  *tail = new_node;
}

void insert_after(Node** tail, Node* node, int value)
{
  Node *new_node = malloc(sizeof *new_node);
  new_node->value = value;
  new_node->previous = node;
  new_node->next = node->next;

  if (node->next != NULL) {
    node->next->previous = new_node;
  } else {
    *tail = new_node;
  }

  node->next = new_node;
}

void print_double_linked_list(Node* head, Node* tail)
{
  while (head != NULL) {
    printf("%d -> ", head->value);
    head = head->next;
  }

  printf("NULL\n");
  printf("\nNULL");

  while (tail != NULL) {
    printf(" <- %d", tail->value);
    tail = tail->previous;
  }

  printf("\n");
}

Node* get_element_in_list(Node* head, Node* tail, int value)
{
  Node* node = NULL;

  while(head != NULL && tail != NULL) {
    if (head->value == value) {
      node = head;
      break;
    }

    if (tail->value == value) {
      node = tail;
      break;
    }

    if (tail == head || head->next == tail) {
      break;
    }

    head = head->next;
    tail = tail->previous;
  }

  return node;
}

// Oque é: uma coleção linear de elementos (nós), onde cada nó armazena um valor e um ponteiro para o próximo nó e outro ponteiro para o nó anterior, fazendo assim uma comunicação bi-direcional.
int main(void)
{
  Node* head = NULL;
  Node* tail = NULL;
  insert_at_start(&head, &tail, 10);
  insert_at_start(&head, &tail, 20);
  insert_at_start(&head, &tail, 60);
  insert_at_start(&head, &tail, 80);
  insert_at_end(&head, &tail, 30);
  insert_at_end(&head, &tail, 40);
  insert_at_end(&head, &tail, 50);
  insert_at_end(&head, &tail, 90);

  Node* node = get_element_in_list(head, tail, 40);
  if (node == NULL) return 0;

  insert_after(&tail, node, 100);

  print_double_linked_list(head, tail);
}
