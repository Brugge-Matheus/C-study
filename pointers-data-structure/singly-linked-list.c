#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
  int value;
  struct Node* next;
} Node;

void inser_in_start(Node** head, int value)
{
  Node* new_node = malloc(sizeof *new_node);
  new_node->value = value;
  new_node->next = *head;
  *head = new_node;
}

void print_singly_list(Node* head)
{
  while (head != NULL) {
    printf("%d -> ", head->value);

    head = head->next;
  }

  printf("NULL\n");
}

// Oque é: uma coleção linear de elementos (nós), onde cada nó armazena um valor e um ponteiro para o próximo nó.
int main(void)
{
  Node* node = NULL;
  inser_in_start(&node, 20);
  inser_in_start(&node, 30);
  inser_in_start(&node, 40);

  print_singly_list(node);

}
