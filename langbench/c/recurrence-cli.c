#include <errno.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

// Exact translation of the user-supplied recurrence, including unsigned wrap.
// Iterative recurrence retaining the previous two values (unsigned wrap).
uint64_t direct(uint64_t n, uint64_t a, uint64_t b) {
    uint64_t previous = a, current = b;
    for (; n > 0; --n) {
        uint64_t next = 3 * current + 2 * previous + 5;
        previous = current;
        current = next;
    }
    return previous;
}

static int parse(const char *text, uint64_t *value) {
    if (!*text) return 0;
    for (const char *p = text; *p; ++p) if (*p < '0' || *p > '9') return 0;
    errno = 0;
    char *end;
    uintmax_t parsed = strtoumax(text, &end, 10);
    if (errno || *end || parsed > UINT64_MAX) return 0;
    *value = (uint64_t)parsed;
    return 1;
}

int main(int argc, char **argv) {
    uint64_t n = 44, a = 2, b = 3;  /* defaults: the benchmark case */
    if (argc > 4 || (argc > 1 && !parse(argv[1], &n)) || (argc > 2 && !parse(argv[2], &a))
        || (argc > 3 && !parse(argv[3], &b))) {
        fputs("usage: recurrence [n [a [b]]] (unsigned 64-bit decimal integers; defaults 44 2 3)\n", stderr);
        return 2;
    }
    uint64_t answer = direct(n, a, b);
    printf("%" PRIu64 "\n", answer);
    return 0;
}
