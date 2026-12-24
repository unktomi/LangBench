/* Iterative C implementation of the original Osprey workload. */
#include "Osprey.Arguments.h"
/* Fibonacci — iterative recurrence. */
#include <stdio.h>
#include <stdint.h>


static int64_t fib(int64_t n) {
    uint64_t previous = 0, current = 1;
    for (; n > 0; --n) {
        uint64_t next = previous + current;
        previous = current;
        current = next;
    }
    return (int64_t)previous;
}

int main(int argc, char **argv) {
    int64_t parameters[1];
    if (!osprey_arguments(argc, argv, 1, parameters)) return 2;
    const int64_t n = parameters[0];
    printf("%lld\n", (long long)fib(n));
    return 0;
}
