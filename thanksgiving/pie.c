#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* An implicit treap stores guests in seating order and subtree sizes by rank. */
typedef struct guest {
    struct guest *left, *right;
    uint32_t priority, size;
    char name[41];
} guest;

static uint32_t size(const guest *p)
{
    return p ? p->size : 0;
}

static void update(guest *p)
{
    p->size = 1 + size(p->left) + size(p->right);
}

static guest *merge(guest *a, guest *b)
{
    if (!a) return b;
    if (!b) return a;
    if (a->priority > b->priority) {
        a->right = merge(a->right, b);
        update(a);
        return a;
    }
    b->left = merge(a, b->left);
    update(b);
    return b;
}

static guest *remove_rank(guest *root, uint32_t rank, guest **removed)
{
    uint32_t left = size(root->left);
    if (rank < left)
        root->left = remove_rank(root->left, rank, removed);
    else if (rank > left)
        root->right = remove_rank(root->right, rank - left - 1, removed);
    else {
        guest *next = merge(root->left, root->right);
        *removed = root;
        return next;
    }
    update(root);
    return root;
}

static void destroy(guest *root)
{
    if (!root) return;
    destroy(root->left);
    destroy(root->right);
    free(root);
}

int main(int argc, char **argv)
{
    unsigned long k = 0;
    const unsigned char *s;
    uint32_t random = 0x12345678u, rank = 0;
    guest *root = NULL;
    char line[43];

    if (argc != 2 || !argv[1][0]) goto usage;
    for (s = (const unsigned char *)argv[1]; *s; ++s) {
        if (*s < '0' || *s > '9') goto usage;
        if (k > (2000000000UL - (*s - '0')) / 10) goto usage;
        k = k * 10 + (*s - '0');
    }
    if (!k) goto usage;

    while (fgets(line, sizeof line, stdin)) {
        size_t n = strlen(line);
        guest *p;
        if (n && line[n - 1] == '\n') line[--n] = '\0';
        if (n && line[n - 1] == '\r') line[--n] = '\0';
        if (!n) continue;
        p = malloc(sizeof *p);
        if (!p) {
            destroy(root);
            return 1;
        }
        random ^= random << 13;
        random ^= random >> 17;
        random ^= random << 5;
        p->left = p->right = NULL;
        p->size = 1;
        p->priority = random;
        memcpy(p->name, line, n + 1);
        root = merge(root, p);
    }
    if (ferror(stdin)) {
        destroy(root);
        return 1;
    }
    if (!root) {
        puts("no guests: more pie for the cook");
        return 0;
    }
    while (size(root) > 1) {
        guest *removed;
        rank = (uint32_t)(((uint64_t)rank + k - 1) % size(root));
        root = remove_rank(root, rank, &removed);
        printf("couch: %s\n", removed->name);
        free(removed);
    }
    printf("last slice: %s\n", root->name);
    free(root);
    return 0;

usage:
    fputs("usage: ./pie k (k >= 1)\n", stderr);
    return 1;
}
