// Giles Reger, 2019

#include <stdbool.h>

typedef char *Value_Type;
// Should be redefined if changing Value_Type
int compare(Value_Type, Value_Type);

struct bstree
{
  Value_Type value;
  struct bstree *left;
  struct bstree *right;
  int height;

  int insert_comparisons;
  int find_comparisons;
  int inserts;
  int finds;
};

struct bstree *initialize_set(int size);
void tidy(struct bstree *);

int max(int num1, int num2);

int get_balance(struct bstree *tree);

struct bstree *right_rotate(struct bstree *tree);

struct bstree *left_rotate(struct bstree *tree);

int size(struct bstree *);

int height(struct bstree *);

int total_comparisons(struct bstree *);

int get_find_comparisons(struct bstree *tree);

int get_insert_comparisons(struct bstree *tree);

void in_order_print(struct bstree *tree);

struct bstree *insert(Value_Type value, struct bstree *set);

bool find(Value_Type value, struct bstree *set);

// Helper functions
void print_set(struct bstree *);
void print_stats(struct bstree *);
