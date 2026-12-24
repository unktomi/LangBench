/* Iterative Hanoi move count with runtime disk count and bounded uint64_t result. */
#include <errno.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static uint64_t hanoi(int disks) {
    uint64_t moves = 0;
    for (int i = 0; i < disks; ++i) moves = 2 * moves + 1;
    return moves;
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
    uint64_t disks = 31;  /* default: the benchmark case */
    if (argc > 2 || (argc == 2 && !parse(argv[1], &disks)) || disks > 63) {
        fputs("usage: hanoi [disks, 0..63] (default 31)\n", stderr);
        return 2;
    }
    printf("%" PRIu64 "\n", hanoi((int)disks));
    return 0;
}
