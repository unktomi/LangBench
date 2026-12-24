/* Iterative C implementation of the original Osprey workload. */
#include "Osprey.Arguments.h"
#include <stdio.h>
#include <stdint.h>

static int64_t tak(int64_t x, int64_t y, int64_t z) {
    typedef struct { int64_t x, y, z, a, b; unsigned phase; } Frame;
    size_t capacity = 64, top = 1;
    Frame *stack = malloc(capacity * sizeof *stack);
    if (!stack) abort();
    stack[0] = (Frame){.x=x, .y=y, .z=z};
    int64_t answer = 0;
    while (top != 0) {
        Frame *f = &stack[top - 1];
        if (f->phase == 0 && f->x <= f->y) {
            answer = f->z; --top; continue;
        }
        Frame next = {0};
        switch (f->phase++) {
            case 0: next = (Frame){.x=f->x-1,.y=f->y,.z=f->z}; break;
            case 1: f->a=answer; next=(Frame){.x=f->y-1,.y=f->z,.z=f->x}; break;
            case 2: f->b=answer; next=(Frame){.x=f->z-1,.y=f->x,.z=f->y}; break;
            default: *f=(Frame){.x=f->a,.y=f->b,.z=answer}; continue;
        }
        if (top == capacity) {
            if (capacity > SIZE_MAX / sizeof *stack / 2) abort();
            capacity *= 2;
            Frame *grown = realloc(stack, capacity * sizeof *stack);
            if (!grown) abort();
            stack = grown;
        }
        stack[top++] = next;
    }
    free(stack);
    return answer;
}

int main(int argc, char **argv) {
    int64_t parameters[3];
    if (!osprey_arguments(argc, argv, 3, parameters)) return 2;
    const int64_t x = parameters[0];
    const int64_t y = parameters[1];
    const int64_t z = parameters[2];
    printf("%lld\n", (long long)tak(x, y, z));
    return 0;
}
