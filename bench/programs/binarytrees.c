/* The same program as binarytrees.kj, in C: a leaf is NULL. */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    struct Node *left, *right;
} Node;

static Node *node(Node *left, Node *right) {
    Node *n = malloc(sizeof(Node));
    if (n == NULL) abort();
    n->left = left;
    n->right = right;
    return n;
}

static Node *make(int depth) {
    if (depth == 0) return node(NULL, NULL);
    return node(make(depth - 1), make(depth - 1));
}

static long count(const Node *tree) {
    if (tree == NULL) return 0;
    return 1 + count(tree->left) + count(tree->right);
}

static void release(Node *tree) {
    if (tree == NULL) return;
    release(tree->left);
    release(tree->right);
    free(tree);
}

int main(void) {
    int maxDepth = 16;
    Node *stretch = make(maxDepth + 1);
    printf("stretch: %ld\n", count(stretch));
    release(stretch);
    Node *longLived = make(maxDepth);
    for (int depth = 4; depth <= maxDepth; depth += 2) {
        long iterations = 1L << (maxDepth - depth + 4);
        long total = 0;
        for (long i = 0; i < iterations; i++) {
            Node *tree = make(depth);
            total += count(tree);
            release(tree);
        }
        printf("%ld trees of depth %d: %ld\n", iterations, depth, total);
    }
    printf("long lived: %ld\n", count(longLived));
    release(longLived);
    return 0;
}
