/* Iterative C implementation of the original Osprey workload. */
#include "Osprey.Arguments.h"
#include <stdio.h>
#include <stdint.h>

static int64_t coin(int64_t k) {
    switch (k) {
        case 1: return 1;
        case 2: return 5;
        case 3: return 10;
        case 4: return 25;
        default: return 50;
    }
}

static int64_t ways(int64_t amount, int64_t kind) {
    if (amount == 0) return 1;
    if (amount < 0 || kind == 0) return 0;
    if ((uint64_t)amount >= SIZE_MAX / sizeof(uint64_t)) abort();
    uint64_t *counts = calloc((size_t)amount + 1, sizeof *counts);
    if (!counts) abort();
    counts[0] = 1;
    for (int64_t k = 1; k <= kind; ++k) {
        int64_t value = coin(k);
        for (int64_t i = value; i <= amount; ++i) counts[i] += counts[i - value];
    }
    uint64_t answer = counts[amount];
    free(counts);
    return (int64_t)answer;
}

int main(int argc, char **argv) {
    int64_t parameters[2];
    if (!osprey_arguments(argc, argv, 2, parameters)) return 2;
    const int64_t amount = parameters[0];
    const int64_t kind = parameters[1];
    printf("%lld\n", (long long)ways(amount, kind));
    return 0;
}
