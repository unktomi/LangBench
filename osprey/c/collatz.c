/* Iterative C implementation of the original Osprey workload. */
#include "Osprey.Arguments.h"
/* Collatz (3n+1) stopping time summed over 1..N — integer division (n/2) in a loop. */
#include <stdio.h>
#include <stdint.h>

static int64_t collatz(int64_t n) {
    int64_t steps = 0;
    while (n != 1) {
        n = n % 2 == 0 ? n / 2 : 3 * n + 1;
        ++steps;
    }
    return steps;
}

int main(int argc, char **argv) {
    int64_t parameters[1];
    if (!osprey_arguments(argc, argv, 1, parameters)) return 2;
    const int64_t limit = parameters[0];
    int64_t acc = 0;
    for (int64_t i = 1; i <= limit; i++) acc += collatz(i);
    printf("%lld\n", (long long)acc);
    return 0;
}
