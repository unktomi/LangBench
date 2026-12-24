/* Iterative C implementation of the original Osprey workload. */
#include "Osprey.Arguments.h"
/* Allocate + traverse many short-lived binary trees — allocation/memory stress.
 * Faithful port of binarytrees.osp: build 1200 trees of depth 13, sum checks. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

typedef struct Tree {
    struct Tree *left;
    struct Tree *right;
} Tree;

static Tree *new_node(void) {
    Tree *node = malloc(sizeof *node);
    if (!node) abort();
    *node = (Tree){0};
    return node;
}

typedef struct { Tree *node; int64_t depth; } Pending;

static Tree *make(int64_t depth, Pending *stack) {
    Tree *root = new_node();
    size_t top = 0;
    stack[top++] = (Pending){root,depth};
    while (top != 0) {
        Pending p = stack[--top];
        if (p.depth == 0) continue;
        p.node->left = new_node();
        p.node->right = new_node();
        stack[top++] = (Pending){p.node->right,p.depth-1};
        stack[top++] = (Pending){p.node->left,p.depth-1};
    }
    return root;
}

static int64_t check(Tree *root, Pending *stack) {
    size_t top=0;
    int64_t count=0;
    stack[top++]=(Pending){root,0};
    while (top != 0) {
        Tree *node=stack[--top].node;
        ++count;
        if (node->right) stack[top++]=(Pending){node->right,0};
        if (node->left) stack[top++]=(Pending){node->left,0};
    }
    return count;
}

static void freetree(Tree *root, Pending *stack) {
    size_t top=0;
    stack[top++]=(Pending){root,0};
    while (top != 0) {
        Tree *node=stack[--top].node;
        if (node->right) stack[top++]=(Pending){node->right,0};
        if (node->left) stack[top++]=(Pending){node->left,0};
        free(node);
    }
}

int main(int argc, char **argv) {
    int64_t parameters[2];
    if (!osprey_arguments(argc, argv, 2, parameters)) return 2;
    const int64_t repetitions = parameters[0];
    const int64_t depth = parameters[1];
    if ((uint64_t)depth >= SIZE_MAX/sizeof(Pending)) return 1;
    Pending *stack=malloc(((size_t)depth+1)*sizeof *stack);
    if (!stack) abort();
    int64_t acc = 0;
    for (int64_t i = 0; i < repetitions; i++) {
        Tree *t = make(depth,stack);
        acc += check(t,stack);
        freetree(t,stack);
    }
    free(stack);
    printf("%lld\n", (long long)acc);
    return 0;
}
