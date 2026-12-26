#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
  int value;
  struct Node* left;
  struct Node* right;
}Node;

void insert_node(Node** root, int value)
{
  if (*root == NULL) {
    Node *new_node = malloc(sizeof *new_node);
    new_node->value = value;
    new_node->left = NULL;
    new_node->right = NULL;

    *root = new_node;
    return;
  }
 
  if (value < (*root)->value) {
    insert_node(&(*root)->left, value);
    return;
  }

  if (value > (*root)->value) {
    insert_node(&(*root)->right, value);
    return;
  }
}

Node* search_node(Node *root, int value)
{
  if (root == NULL || root->value == value) {
    return root;
  }

  if (value < root->value) {
    return search_node(root->left, value);
  }

  return search_node(root->right, value);

}

void print_binary_tree(Node* root, int depth)
{
  if (root == NULL) return;

  print_binary_tree(root->right, depth + 1);
  printf("%*s%d\n", depth * 4, "", root->value);
  print_binary_tree(root->left, depth + 1);
}

int main(void)
{
  Node *root = NULL;
  insert_node(&root, 100);
  insert_node(&root, 90);
  insert_node(&root, 95);
  insert_node(&root, 40);
  insert_node(&root, 60);
  insert_node(&root, 120);
  insert_node(&root, 110);
  insert_node(&root, 20);

  Node *n = search_node(root, 100);

  print_binary_tree(root, 0);

}
