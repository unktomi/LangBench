/* Iterative C implementation of the original Osprey workload. */
#include "Osprey.Arguments.h"
static int64_t gcd(int64_t a, int64_t b) {
    while (b != 0) {
        int64_t remainder = a % b;
        a = b;
        b = remainder;
    }
    return a;
}

int main(int argc, char **argv) {
    int64_t parameters[1];
    if (!osprey_arguments(argc, argv, 1, parameters)) return 2;
    const int64_t limit = parameters[0];
    int64_t acc = 0;
    for (int64_t i = 1; i <= limit; i++) {
        acc += gcd(i, 1234567);
    }
    printf("%lld\n", (long long)acc);
    return 0;
}
