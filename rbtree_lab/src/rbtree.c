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

static void toggle_color(node_t *n)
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

static void filp_colors(node_t *p, node_t *c1, node_t *c2)
{
  int to_parent = p->color == RBTREE_BLACK &&
                  c1->color == RBTREE_RED && c2->color == RBTREE_RED;
  int to_child = p->color == RBTREE_RED &&
                 c1->color == RBTREE_BLACK && c2->color == RBTREE_BLACK;

  if (to_parent || to_child)
  {
    toggle_color(p);
    toggle_color(c1);
    toggle_color(c2);
  }
}

// child를 parent위치로 이식하기
static void transplant(rbtree *t, node_t *p, node_t *c)
{
  // 부모에서 자식 연결
  if (p->parent == t->nil)
  {
    t->root = c;
  }
  else if (p->parent->left == p)
  {
    p->parent->left = c;
  }
  else
  {
    p->parent->right = c;
  }
  // if (c != t->nil)
  // {
  // 부모 변경
  c->parent = p->parent;
  // }
}

static void rotate_right(rbtree *t, node_t *p)
{
  node_t *new_p = p->left;
  transplant(t, p, new_p);

  node_t *sub = new_p->right;
  p->left = sub;
  if (sub != t->nil)
  {
    sub->parent = p;
  }

  new_p->right = p;
  p->parent = new_p;
}

static void rotate_left(rbtree *t, node_t *p)
{
  node_t *new_p = p->right;
  transplant(t, p, new_p);

  node_t *sub = new_p->left;
  p->right = sub;
  if (sub != t->nil)
  {
    sub->parent = p;
  }

  new_p->left = p;
  p->parent = new_p;
}

static void rb_rotate(rbtree *t, node_t *p, node_t *c)
{
  if (p->color != c->color)
  {
    toggle_color(p);
    toggle_color(c);
  }

  if (p->left == c)
  {
    rotate_right(t, p);
  }
  else
  {
    rotate_left(t, p);
  }
}

static void rb_insert_fixup(rbtree *t, node_t *cur)
{
  node_t *p = cur->parent;
  if (p == t->nil)
  {
    // cur가 루트일 때
    cur->color = RBTREE_BLACK;
    return;
  }
  if (p->color == RBTREE_BLACK)
  {
    return; // p가 black이면 규칙 문제 없음
  }

  // 부모가 red (부모가 red면, gp도 항상 존재함)
  node_t *gp = cur->parent->parent;
  int is_parent_left = gp->left == p;
  int is_cur_left = p->left == cur;
  node_t *uncle = is_parent_left ? gp->right : gp->left;

  if (uncle->color == RBTREE_RED)
  {
    filp_colors(gp, p, uncle);
    rb_insert_fixup(t, gp);
  }
  else
  {
    // 삼촌이 black
    if (is_parent_left ^ is_cur_left)
    {
      // gp->p->cur가 꺾인 상태
      rb_rotate(t, p, cur);
      p = cur;
    }
    rb_rotate(t, gp, p);
  }
}

node_t *rbtree_insert(rbtree *t, const key_t key)
{
  node_t *inserted = bst_insert(t, key);
  rb_insert_fixup(t, inserted);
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

node_t *tree_min(rbtree *t, node_t *root)
{
  if (root->left == t->nil)
  {
    return root;
  }
  tree_min(t, root->left);
}

node_t *rbtree_min(const rbtree *t)
{
  return tree_min(t, t->root);
}

node_t *tree_max(rbtree *t, node_t *root)
{
  if (root->right == t->nil)
  {
    return root;
  }
  tree_max(t, root->right);
}

node_t *rbtree_max(const rbtree *t)
{
  return tree_max(t, t->root);
}

// node_t *rbtree_max(const rbtree *t)
// {
//   node_t *cur = t->root;
//   while (cur->right != t->nil)
//   {
//     cur = cur->right;
//   }
//   return cur;
// }

#define NOTNIL(t, v) ((v) != (t)->nil)

typedef struct _erased
{
  node_t *erased;
  node_t *replacement;
} Erased;

Erased bst_erase(rbtree *t, key_t key)
{
  node_t *del_node = rbtree_find(t, key);
  Erased res = {t->nil, t->nil};
  if (del_node == NULL)
  {
    return res;
  }

  int childs = NOTNIL(t, del_node->left) + NOTNIL(t, del_node->right);
  if (childs == 0)
  {
    transplant(t, del_node, t->nil);
    res.erased = del_node;
  }
  else if (childs == 1)
  {
    node_t *child = del_node->left != t->nil ? del_node->left : del_node->right;
    transplant(t, del_node, child);
    res.erased = del_node;
    res.replacement = child;
  }
  else
  {
    node_t *successor = tree_min(t, del_node->right);
    del_node->key = successor->key;
    transplant(t, successor, successor->right);
    res.erased = successor;
    res.replacement = successor->right;
  }

  return res;
}

void rb_erase_fixup(rbtree *t, node_t *rep)
{
  if (rep == t->root || rep->color == RBTREE_RED)
  {
    // 대체한 노드가 루트나, red-and-black 일 때 black으로 변경 후 종료
    rep->color = RBTREE_BLACK;
    return;
  }
  node_t *p = rep->parent;
  int is_left = p->left == rep;
  int bro_is_left = !is_left;

  node_t *bro = bro_is_left ? p->left : p->right;
  node_t *inner_nephew = bro_is_left ? bro->right : bro->left;
  node_t *outer_nephew = !bro_is_left ? bro->right : bro->left;

  // case1
  if (bro->color == RBTREE_RED)
  {
    rb_rotate(t, p, bro);
    return rb_erase_fixup(t, rep);
  }
  // case2
  if (inner_nephew->color == RBTREE_BLACK && outer_nephew->color == RBTREE_BLACK)
  {
    bro->color = RBTREE_RED; // 부모에게 EB 넘기고, Red 전파
    return rb_erase_fixup(t, p);
  }

  // bro의 자식 둘다 black은 아닐 때,

  // case3
  if (outer_nephew->color == RBTREE_BLACK)
  {
    rb_rotate(t, bro, inner_nephew);
    outer_nephew = bro; // outer_nephew가 red가 된다. (case 4로 만듦)
    bro = inner_nephew;
  }

  // outer_nephew가 red
  // case4
  rb_rotate(t, p, bro);
  // 회전 후 bh가 모자라진 Red를 black으로 바꿔 해결
  outer_nephew->color = RBTREE_BLACK;
}

int rbtree_erase(rbtree *t, node_t *p)
{
  Erased res = bst_erase(t, p->key);
  node_t *erased = res.erased,
         *replacement = res.replacement;

  if (erased == t->nil)
  {
    // 지우려는 노드 없음, 삭제 실패
    return -1;
  }
  if (erased->color == RBTREE_RED)
  {
    // 레드 삭제시 정상 삭제 종료
    free(erased);
    return 0;
  }

  // 지운 노드가 black 일 때, fixup후 종료
  rb_erase_fixup(t, replacement);
  free(erased);
  return 0;
}

typedef struct _linked_node
{
  key_t key;
  struct _linked_node *next;
} linked_node;

linked_node *new_linked_node(key_t *key)
{
  linked_node *node = malloc(sizeof(linked_node));
  node->key = key;
  node->next = NULL;
  return node;
}

typedef struct _queue
{
  linked_node *head;
  linked_node *tail;
} queue;

void enqueue(queue *q, key_t v)
{
  linked_node *n = new_linked_node(v);
  if (q->head == NULL)
  {
    q->head = q->tail = n;
    return;
  }
  q->tail->next = n;
  q->tail = n;
}

int dequeue(queue *q)
{
  linked_node *h = q->head;
  q->head = h->next;
  return h->key;
}

void inorder_traversal(rbtree *t, node_t *cur, queue *q)
{
  if (cur == t->nil)
  {
    return;
  }
  inorder_traversal(t, cur->left, q);
  enqueue(q, cur->key);
  inorder_traversal(t, cur->right, q);
}

int rbtree_to_array(const rbtree *t, key_t *arr, const size_t n)
{
  queue q = {NULL, NULL};
  inorder_traversal(t, t->root, &q);

  // rbtree to array 중위순회결과 담기
  for (int i = 0; i < n; i++)
  {
    arr[i] = dequeue(&q);
  }

  node_t *cur = t->root;
  return 0;
}
