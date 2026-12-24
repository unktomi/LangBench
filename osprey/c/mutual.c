/* Iterative C implementation of the original Osprey workload. */
#include "Osprey.Arguments.h"
#include <stdint.h>
#include <stdio.h>

static int is_even(int64_t n) {
    return n % 2 == 0;
}

int main(int argc, char **argv) {
    int64_t parameters[1];
    if (!osprey_arguments(argc, argv, 1, parameters)) return 2;
    const int64_t limit = parameters[0];
    int64_t acc = 0;
    for (int64_t i = 1; i <= limit; i++) {
        if (is_even(i % 1000)) {
            acc += 1;
        }
    }
    printf("%lld\n", (long long)acc);
    return 0;
}
