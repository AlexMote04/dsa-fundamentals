#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#define __USE_BSD
#include <string.h>
#include <math.h>

#include "global.h"
#include "hashset.h"

// Can be redefined if Value_Type changes
int compare(Value_Type a, Value_Type b)
{
  return strcmp(a, b);
}

// Helper functions for finding prime numbers
bool isPrime(int n)
{
  for (int i = 2; i * i <= n; i++)
    if (n % i == 0)
      return false;
  return true;
}

int nextPrime(int n)
{
  for (; !isPrime(n); n++)
    ;
  return n;
}

// Your code

struct hashset *initialize_set(int size)
{
  // Allocate memory for the hashset
  struct hashset *set = malloc(sizeof(struct hashset));
  if (set == NULL)
  {
    return NULL;
  }

  // Ensure table size is prime
  size = !isPrime(size) ? nextPrime(size) : size;

  // Allocate memory for the cells
  set->cells = malloc(size * sizeof(cell));
  if (set->cells == NULL)
  {
    free(set);
    return NULL;
  }

  // Initialize cells
  for (int i = 0; i < size; i++)
  {
    set->cells[i].state = empty;
  }

  // Initialize other fields
  set->size = size;
  set->num_entries = 0;
  set->collision = 0;

  return set;
}

void tidy(struct hashset *set)
{
  // Check set isn't NULL before dereferencing
  if (set == NULL)
  {
    return;
  }
  else if (set->cells == NULL)
  {
    free(set);
    return;
  }

  for (int i = 0; i < set->size; i++)
  {
    if (set->cells[i].state == in_use)
    {
      free(set->cells[i].element);
    }
  }

  free(set->cells);
  free(set);
}

int size(struct hashset *set)
{
  // TODO return number of values stored in table
  if (set == NULL)
  {
    return 0;
  }

  return set->num_entries;
}

unsigned long h1(unsigned char *str)
{
  // Implemented using the djb2 hash function
  unsigned long hash = 5381;
  int c;

  while (c = *str++)
    hash = ((hash << 5) + hash) + c;
  return hash;
}

unsigned long h2(unsigned char *str, int table_size)
{
  unsigned long hash = 0;
  int c;

  while ((c = *str++))
  {
    hash = c + (hash << 6) + (hash << 16) - hash;
  }

  // Ensure the step size is non-zero
  return 1 + (hash % (table_size - 1));
}

struct hashset *insert(Value_Type value, struct hashset *set)
{
  set->accesses++;

  // Check if rehashing is needed
  float load_factor = (float)set->num_entries / set->size;

  if (load_factor > 0.7)
  {
    // Initialise new table with increased capacity
    struct hashset *new_set = initialize_set(set->size * 2);

    // Keep track of stats
    new_set->collision = set->collision;
    new_set->accesses = set->accesses;
    new_set->rehashes = set->rehashes + 1;

    // Insert previous values into the new set
    for (int i = 0; i < set->size; i++)
    {
      if (set->cells[i].state == in_use)
      {
        new_set = insert(set->cells[i].element, new_set);
      }
    }

    // Tidy old table
    tidy(set);

    set = new_set;
  }

  // Get the index of the first unused cell
  unsigned long index1 = h1(value);
  unsigned long index = index1 % set->size;

  if (set->cells[index].state == in_use)
  {
    // Check for duplicates
    if (!strcmp(set->cells[index].element, value))
    {
      return set;
    }

    set->collision++;

    // Use double hashing
    unsigned long index2 = h2(value, set->size);

    for (int i = 1; set->cells[index].state == in_use; i++)
    {
      // Check for duplicates
      if (!strcmp(set->cells[index].element, value))
      {
        return set;
      }

      set->collision++;
      index = (index1 + i * index2) % set->size;
    }
  }

  // Insert value into the cell
  set->cells[index].element = malloc(strlen(value) + 1);
  if (set->cells[index].element == NULL)
    return NULL;

  strcpy(set->cells[index].element, value);
  set->num_entries++;
  set->cells[index].state = in_use;
  return set;
}

bool find(Value_Type value, struct hashset *set)
{
  set->accesses++;

  // Check first index
  unsigned long index1 = h1(value);
  unsigned long index = index1 % set->size;

  // Can't be in the set if hashed index is empty
  if (set->cells[index].state == empty)
  {
    return false;
  }

  // Check if string values are the same
  if (!strcmp(set->cells[index].element, value))
  {
    return true;
  }

  set->collision++;

  // Use double hashing
  unsigned long index2 = h2(value, set->size);

  for (int i = 1; i < set->size && set->cells[index].state == in_use; i++)
  {
    // Check for duplicates
    if (!strcmp(set->cells[index].element, value))
    {
      return true;
    }

    index = (index1 + i * index2) % set->size;
    set->collision++;
  }

  return false;
}

void print_set(struct hashset *set)
{
  // TODO code for printing hash table
  printf("Elements in hashset:");

  for (int i = 0; i < set->size; i++)
  {
    if (set->cells[i].state == in_use)
    {
      printf(" %s", set->cells[i].element);
    }
  }
  printf("\n");
}

void print_stats(struct hashset *set)
{
  // TODO code for printing statistics
  float collisions_per_access = (float)set->collision / set->accesses;

  printf("Total collisions: %d\nTotal rehashes: %d\nAverage Number of collisions per access: %f\n", set->collision, set->rehashes, collisions_per_access);
}
