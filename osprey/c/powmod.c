/* Iterative C implementation of the original Osprey workload. */
#include "Osprey.Arguments.h"
/* Sum of modular exponentiation: sum of i^20 mod P for i in 1..N, naive repeated multiply. */
#include <stdio.h>
#include <stdint.h>

static const int64_t P = 1000000007;

static int64_t powmod(int64_t base, int64_t e, int64_t acc) {
    for (; e > 0; --e) acc = (acc * base) % P;
    return acc;
}

int main(int argc, char **argv) {
    int64_t parameters[1];
    if (!osprey_arguments(argc, argv, 1, parameters)) return 2;
    const int64_t limit = parameters[0];
    int64_t acc = 0;
    for (int64_t i = 1; i <= limit; i++) {
        acc = (acc + powmod(i, 20, 1)) % P;
    }
    printf("%lld\n", (long long)acc);
    return 0;
}
