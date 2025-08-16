#include "rbtree.h"

#include <stdlib.h>

rbtree *new_rbtree(void)
{
  // tree struct 생성
  rbtree *tree = calloc(1, sizeof(rbtree));
  if (tree == NULL)
  {
    return NULL;
  }

  // tree nil(sentinel) 생성
  tree->nil = calloc(1, sizeof(node_t));
  if (tree->nil == NULL)
  {
    free(tree);
    return NULL;
  }
  tree->nil->color = RBTREE_BLACK;
  tree->nil->left = tree->nil->right = tree->nil->parent = tree->nil;
  tree->root = tree->nil; // 트리의 sentinel - nil
  return tree;
}

// ---

static void free_subtree(rbtree *t, node_t *root)
{
  if (root == t->nil)
  {
    return;
  }
  free_subtree(t, root->left);
  free_subtree(t, root->right);
  free(root);
}

void delete_rbtree(rbtree *t)
{
  if (!t)
  {
    return;
  }
  free_subtree(t, t->root);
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
  while (cur != t->nil)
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
  // nil 까지 찾지 못함
  return NULL;
}

node_t *rbtree_min(const rbtree *t)
{
  node_t *cur = t->root;
  while (cur->left != t->nil)
  {
    cur = cur->left;
  }
  return cur;
}

node_t *rbtree_max(const rbtree *t)
{
  node_t *cur = t->root;
  while (cur->right != t->nil)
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
  // arr list -> rbtree (insert)
  // rbtree to array

  node_t *cur = t->root;
  return 0;
}
