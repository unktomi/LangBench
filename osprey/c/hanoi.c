/* Iterative C implementation of the original Osprey workload. */
#include "Osprey.Arguments.h"
#include <stdint.h>
#include <stdio.h>

int64_t hanoi(int64_t n, int64_t acc) {
    uint64_t moves = 0;
    for (; n > 0; --n) moves = 2 * moves + 1;
    return (int64_t)((uint64_t)acc + moves);
}

int main(int argc, char **argv) {
    int64_t parameters[1];
    if (!osprey_arguments(argc, argv, 1, parameters)) return 2;
    const int64_t n = parameters[0];
    printf("%lld\n", (long long)hanoi(n, 0));
    return 0;
}
