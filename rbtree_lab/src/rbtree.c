#include "rbtree.h"

#include <stdlib.h>

rbtree *new_rbtree(void)
{
  rbtree *tree = malloc(sizeof(rbtree));
  tree->root = NULL;
  tree->nil = calloc(1, sizeof(node_t));
  tree->nil->color = RBTREE_BLACK;
  return tree;
}

// ---

void delete_tree(node_t **n)
{
  if ((*n) == NULL)
  {
    return;
  }
  delete_tree(&((*n)->left));
  delete_tree(&((*n)->right));
  free(*n);
  *n = NULL;
}

void delete_rbtree(rbtree *t)
{
  delete_tree(&(t->root));
  free(t);
}

node_t *rbtree_insert(rbtree *t, const key_t key)
{
  // TODO: implement insert
  return t->root;
}

node_t *rbtree_find(const rbtree *t, const key_t key)
{
  // TODO: implement find
  return t->root;
}

node_t *rbtree_min(const rbtree *t)
{
  node_t *cur = t->root;
  while (cur->left != NULL)
  {
    cur = cur->left;
  }
  return cur;
}

node_t *rbtree_max(const rbtree *t)
{
  node_t *cur = t->root;
  while (cur->right != NULL)
  {
    cur = cur->right;
  }
  return cur;
}

int rbtree_erase(rbtree *t, node_t *p)
{
  // TODO: implement erase
  return 0;
}

int rbtree_to_array(const rbtree *t, key_t *arr, const size_t n)
{
  // TODO: implement to_array
  return 0;
}
