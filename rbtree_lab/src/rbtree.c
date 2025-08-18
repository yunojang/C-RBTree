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

// --- free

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

// -- utils

node_t *new_node(rbtree *t, node_t *parent, key_t key)
{
  node_t *node = malloc(sizeof(node_t));
  node->key = key;
  node->color = RBTREE_RED;
  node->parent = parent;
  node->left = node->right = t->nil;
}

node_t *bst_insert(rbtree *t, const key_t key)
{
  node_t *parent = t->nil;
  node_t **cur = &(t->root);
  while ((*cur) != t->nil)
  {
    parent = *cur;
    if (key <= (*cur)->key)
    {
      cur = &((*cur)->left);
    }
    else
    {
      cur = &((*cur)->right);
    }
  }

  // cur: 포인터의 주소값
  // *cur -> parent의 left혹은 right에 새 노드를 설정.
  *cur = new_node(t, parent, key);
  return *cur;
}

static black(node_t *n, int extra_black)
{
  return n ? ((n->color == RBTREE_BLACK ? 1 : 0) + extra_black) : 0;
}

static void change_color(node_t *n)
{
  if (!n)
  {
    return;
  }

  if (black(n, 0))
  {
    n->color = RBTREE_RED;
  }
  else
  {
    n->color = RBTREE_BLACK;
  }
}

static void flipColors(node_t *p, node_t *c1, node_t *c2)
{
  int to_parent = p->color == RBTREE_BLACK && c1->color == RBTREE_RED && c2->color == RBTREE_RED;
  int to_child = p->color == RBTREE_RED && c1->color == RBTREE_BLACK && c2->color == RBTREE_BLACK;

  if (to_parent || to_child)
  {
    change_color(p);
    change_color(c1);
    change_color(c2);
  }
}

static void rotate_right(rbtree *t, node_t *p)
{
  node_t *new_p = p->left;
  // 부모 연결
  new_p->parent = p->parent;
  // 부모에서 자식 연결
  if (new_p->parent == t->nil)
  {
    t->root = new_p;
  }
  else if (new_p->parent->left == p)
  {
    new_p->parent->left = new_p;
  }
  else
  {
    new_p->parent->right = new_p;
  }

  node_t *sub = new_p->right;
  p->left = sub;
  if (sub != t->nil)
  {
    sub->parent = p;
  }

  new_p->right = p;
  p->parent = new_p;
}

// static void rotate_right(node_t *p)
// {
//   node_t *new_p = p->left;
//   new_p->parent = p->parent;

//   p->parent = new_p;
//   p->left = new_p->right;
//   new_p->right->parent = p;

//   new_p->right = p;
// }

static void rotate_left(rbtree *t, node_t *p)
{
  node_t *new_p = p->right;
  // 부모 연결
  new_p->parent = p->parent;
  // 부모에서 자식 연결
  if (new_p->parent == t->nil)
  {
    t->root = new_p;
  }
  else if (new_p->parent->left == p)
  {
    new_p->parent->left = new_p;
  }
  else
  {
    new_p->parent->right = new_p;
  }

  node_t *sub = new_p->left;
  p->right = sub;
  if (sub != t->nil)
  {
    sub->parent = p;
  }

  new_p->left = p;
  p->parent = new_p;
}

// static void rotate_left(node_t *p)
// {
//   node_t *new_p = p->right;
//   new_p->parent = p->parent;

//   p->parent = new_p;
//   p->right = new_p->left;
//   new_p->left->parent = p;

//   new_p->left = p;
// }

static void rbtree_insert_fixup(rbtree *t, node_t *cur)
{
  node_t *p = cur->parent;
  if (p == t->nil)
  {
    cur->color = RBTREE_BLACK;
    return;
  }
  if (p->color == RBTREE_BLACK)
  {
    return;
  }

  // 부모가 red (부모가 red면, gp도 항상 존재함)
  node_t *gp = cur->parent->parent;
  int is_parent_left = gp->left == p;
  int is_cur_left = p->left == cur;
  node_t *uncle = is_parent_left ? gp->right : gp->left;

  // 삼촌이 red
  if (uncle->color == RBTREE_RED)
  {
    flipColors(gp, p, uncle);
    rbtree_insert_fixup(t, gp);
  }
  // 삼촌이 black
  else
  {
    // 꺾인 상태
    if (is_parent_left ^ is_cur_left)
    {
      if (is_cur_left)
      {
        rotate_right(t, p);
      }
      else
      {
        rotate_left(t, p);
      }
      p = cur;
    }

    change_color(gp);
    change_color(p);
    if (is_parent_left)
    {
      rotate_right(t, gp);
    }
    else
    {
      rotate_left(t, gp);
    }
  }
}

node_t *rbtree_insert(rbtree *t, const key_t key)
{
  node_t *inserted = bst_insert(t, key);
  rbtree_insert_fixup(t, inserted);
  return inserted;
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
