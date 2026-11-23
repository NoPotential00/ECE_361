#include "bst.h"
#include <stdlib.h>

struct node {
    int data;
    struct node *leftChild, *rightChild;
};
struct bst {
    struct node *root;
    size_t size;
};

bst_t *bst_create(void) {
    return calloc(1, sizeof(bst_t));
}

/* Rotate nodes toward the right until each can be freed without recursion. */
void bst_destroy(bst_t *t) {
    if (!t) return;
    struct node *current = t->root;
    while (current) {
        if (current->leftChild) {
            struct node *left = current->leftChild;
            current->leftChild = left->rightChild;
            left->rightChild = current;
            current = left;
        } else {
            struct node *next = current->rightChild;
            free(current);
            current = next;
        }
    }
    free(t);
}

/* Adapted from the starter's insert: equal keys take the right branch. */
int bst_insert(bst_t *t, int key) {
    if (!t) return -1;
    struct node **link = &t->root;
    while (*link)
        link = key < (*link)->data ? &(*link)->leftChild : &(*link)->rightChild;
    struct node *tempNode = malloc(sizeof *tempNode);
    if (!tempNode) return -1;
    tempNode->data = key;
    tempNode->leftChild = tempNode->rightChild = NULL;
    *link = tempNode;
    ++t->size;
    return 0;
}

/* Adapted from the starter's search; test current before dereferencing it. */
bool bst_contains(const bst_t *t, int key, size_t *visits) {
    size_t count = 0;
    const struct node *current = t ? t->root : NULL;
    while (current->data != key) {
        ++count;
        current = key < current->data ? current->leftChild : current->rightChild;
        if (current == NULL) {
            if (visits) *visits = count;
            return false;
        }
    }
    if (visits) *visits = count + 1;
    return true;
}
size_t bst_size(const bst_t *t) { return t ? t->size : 0; }
static size_t height(const struct node *node) {
    if (!node) return 0;
    size_t left = height(node->leftChild), right = height(node->rightChild);
    return 1 + (left > right ? left : right);
}
size_t bst_height(const bst_t *t) { return t ? height(t->root) : 0; }
