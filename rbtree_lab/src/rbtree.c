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

static void delete_tree(node_t *root)
{
  if (root == NULL)
  {
    return;
  }
  delete_tree(root->left);
  delete_tree(root->right);
  free(root);
}

void delete_rbtree(rbtree *t)
{
  delete_tree(t->root);
  free(t->nil);
  free(t);
}

node_t *rbtree_insert(rbtree *t, const key_t key)
{
  // TODO: implement insert
  return t->root;
}

node_t *rbtree_find(const rbtree *t, const key_t key)
{
  node_t *cur = t->root;
  while (cur != NULL)
  {
    if (cur->key == key)
    {
      return cur;
    }

    if (key < cur->key)
    {
      cur = cur->left;
    }
    else
    {
      cur = cur->right;
    }
  }
  return NULL;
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
  return 0;
}

int rbtree_to_array(const rbtree *t, key_t *arr, const size_t n)
{
  if (arr == NULL || t == NULL)
  {
    return 1;
  }
  // arr list -> rbtree (insert)
  // rbtree to array

  node_t *cur = t->root;
  return 0;
}
