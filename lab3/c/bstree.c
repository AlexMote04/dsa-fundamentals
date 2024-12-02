#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#define __USE_BSD
#include <string.h>

#include "global.h"
#include "bstree.h"

// Can be redefined if Value_Type changes
int compare(Value_Type a, Value_Type b)
{
  return strcmp(a, b);
}

struct bstree *initialize_set(int size)
{
  // An empty tree is represented by NULL
  return NULL;
}

void tidy(struct bstree *tree)
{
  if (tree)
  {
    tidy(tree->left);
    tidy(tree->right);
    // assumes tree owns value memory
    free(tree->value);
    free(tree);
  }
}

int max(int num1, int num2)
{
  return num1 > num2 ? num1 : num2;
}

int size(struct bstree *tree)
{
  if (tree)
  {
    return 1 + size(tree->left) + size(tree->right);
  }
  return 0;
}

int get_balance(struct bstree *tree)
{
  if (!tree)
  {
    return 0;
  }
  int left_height = tree->left ? tree->left->height : -1;
  int right_height = tree->right ? tree->right->height : -1;
  return left_height - right_height;
}

struct bstree *right_rotate(struct bstree *tree)
{
  struct bstree *prev_root = tree;
  struct bstree *new_root = prev_root->left;
  struct bstree *temp = new_root->right;

  new_root->right = prev_root;
  prev_root->left = temp;

  // Update heights
  prev_root->height = max(prev_root->left ? prev_root->left->height : -1,
                          prev_root->right ? prev_root->right->height : -1) +
                      1;
  new_root->height = max(new_root->left ? new_root->left->height : -1,
                         new_root->right ? new_root->right->height : -1) +
                     1;

  return new_root;
}

struct bstree *left_rotate(struct bstree *tree)
{
  struct bstree *prev_root = tree;
  struct bstree *new_root = prev_root->right;
  struct bstree *temp = new_root->left;

  new_root->left = prev_root;
  prev_root->right = temp;

  // Update heights
  prev_root->height = max(prev_root->left ? prev_root->left->height : -1,
                          prev_root->right ? prev_root->right->height : -1) +
                      1;
  new_root->height = max(new_root->left ? new_root->left->height : -1,
                         new_root->right ? new_root->right->height : -1) +
                     1;

  return new_root;
}

struct bstree *insert(Value_Type value, struct bstree *tree)
{
  if (tree)
  {
    // TODO if tree is not NULL then insert into the correct sub-tree
    if (strcmp(value, tree->value) > 0)
    {
      tree->right = insert(value, tree->right);
    }
    else if (strcmp(value, tree->value) < 0)
    {
      tree->left = insert(value, tree->left);
    }
    // If the string are equal, do nothing
    tree->height = max(tree->right->height, tree->left->height) + 1;
  }
  else
  {
    // TODO otherwise create a new node containing the value
    tree = malloc(sizeof(struct bstree));

    tree->value = malloc(sizeof(Value_Type) * (strlen(value) + 1));
    strcpy(tree->value, value);

    tree->left = NULL;
    tree->right = NULL;
    tree->height = 0;
    tree->comparisons = 0;
    tree->inserts = 0;
    tree->finds = 0;

    return tree;
  }

  // Ensure tree is balanced
  if (get_balance(tree) > 1)
  {
    if (get_balance(tree->left) < 0)
    {
      // Left-Right rotation
      tree->left = left_rotate(tree->left);
    }
    // Right rotation
    tree = right_rotate(tree);
  }
  else if (get_balance(tree) < -1)
  {
    if (get_balance(tree->right) > 0)
    {
      // Left-Right rotation
      tree->right = right_rotate(tree->right);
    }
    // Left rotation
    tree = left_rotate(tree);
  }

  return tree;
}

bool find(Value_Type value, struct bstree *tree)
{
  if (tree)
  {
    // TODO complete the find function
    int res = strcmp(value, tree->value);
    if (res > 0)
    {
      find(value, tree->right);
    }
    else if (res < 0)
    {
      find(value, tree->left);
    }

    return true;
  }
  // if tree is NULL then it contains no values
  return false;
}

void in_order_print(struct bstree *tree)
{
  if (tree)
  {
    in_order_print(tree->left);
    printf(" %s", tree->value);
    in_order_print(tree->right);
  }
}

// You can update this if you want
void print_set(struct bstree *tree)
{
  printf("Elements of set:");
  // TODO update code to print binary tree
  in_order_print(tree);
  printf("\n");
}

void print_stats(struct bstree *tree)
{
  // TODO update code to record and print statistics
}
