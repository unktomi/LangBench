/* Expression tree — build a heap-allocated tree, then evaluate it. */
#include "Osprey.Repeat.h"
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define MINSTD 16807
#define MODULUS 2147483647
#define BIG_MOD 1000000007

#define TAG_LIT 0
#define TAG_ADD 1
#define TAG_MUL 2

static int64_t r1(int64_t x) { return (x * MINSTD) % MODULUS; }

static int64_t hash_at(int64_t s, int64_t i) { return r1(r1(s + i)); }

static int64_t read_seed(void) {
    char line[256];
    int64_t m = 0;
    if (fgets(line, sizeof line, stdin) != NULL) {
        char *end = NULL;
        long long parsed = strtoll(line, &end, 10);
        if (end != line) {
            m = (int64_t)parsed;
        }
    }
    if (m == 0) {
        return 1;
    }
    uint64_t val = 0;
    FILE *f = fopen("/dev/urandom", "rb");
    if (f != NULL) {
        if (fread(&val, sizeof val, 1, f) != 1) {
            val = 0;
        }
        fclose(f);
    }
    return (int64_t)(val % 2147483646) + 1;
}

struct Expr {
    int tag;
    int64_t v;
    struct Expr *l, *r;
};

enum { DEPTH = 14, STACK_CAPACITY = 2*DEPTH+3 };
typedef struct { struct Expr *node; int64_t index, depth; } BuildFrame;
typedef struct { struct Expr *node; int visited; } EvalFrame;

static struct Expr *new_expr(void) {
    struct Expr *e=malloc(sizeof *e);
    if (!e) abort();
    *e=(struct Expr){0};
    return e;
}

static struct Expr *build(int64_t seed, int64_t index) {
    BuildFrame stack[STACK_CAPACITY];
    struct Expr *root=new_expr();
    size_t top=0;
    stack[top++]=(BuildFrame){root,index,DEPTH};
    while(top) {
        BuildFrame f=stack[--top];
        int64_t word=hash_at(seed,f.index);
        if(f.depth==0) {
            f.node->tag=TAG_LIT;
            f.node->v=word%1000;
        } else {
            f.node->tag=word%2==0?TAG_ADD:TAG_MUL;
            f.node->l=new_expr(); f.node->r=new_expr();
            stack[top++]=(BuildFrame){f.node->r,f.index*2+2,f.depth-1};
            stack[top++]=(BuildFrame){f.node->l,f.index*2+1,f.depth-1};
        }
    }
    return root;
}

static int64_t eval(struct Expr *root) {
    EvalFrame stack[STACK_CAPACITY];
    size_t top=0;
    stack[top++]=(EvalFrame){root,0};
    while(top) {
        EvalFrame f=stack[--top];
        struct Expr *e=f.node;
        if(e->tag==TAG_LIT) continue;
        if(f.visited) {
            e->v=(e->tag==TAG_ADD?e->l->v+e->r->v:e->l->v*e->r->v)%BIG_MOD;
        } else {
            stack[top++]=(EvalFrame){e,1};
            stack[top++]=(EvalFrame){e->r,0};
            stack[top++]=(EvalFrame){e->l,0};
        }
    }
    return root->v;
}

static void destroy(struct Expr *root) {
    struct Expr *stack[STACK_CAPACITY];
    size_t top=0;
    stack[top++]=root;
    while(top) {
        struct Expr *e=stack[--top];
        if(e->r) stack[top++]=e->r;
        if(e->l) stack[top++]=e->l;
        free(e);
    }
}

static int64_t benchmark(int64_t seed) {

    int64_t acc = 0;
    for (int64_t t = 0; t < 10; t++) {
        struct Expr *tree = build(seed + t * 7, 1);
        acc = (acc + eval(tree)) % BIG_MOD;
        destroy(tree);
    }

    return acc;
}

int main(int argc, char **argv) {
    const uint64_t reps = osprey_repetitions(argc, argv);
    if (!reps) return 2;
    const int64_t seed = read_seed();
    uint64_t digest = 0;
    for (uint64_t i = 0; i < reps; ++i)
        digest = digest * UINT64_C(1099511628211) + (uint64_t)benchmark(seed + (int64_t)i);
    printf("%" PRIu64 "\n", digest);
    return 0;
}
