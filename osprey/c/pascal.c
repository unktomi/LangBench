/* Iterative C implementation of the original Osprey workload. */
#include "Osprey.Arguments.h"
/* Binomial coefficient via iterative Pascal recurrence C(n,k)=C(n-1,k-1)+C(n-1,k). */
#include <stdio.h>
#include <stdint.h>

static int64_t binom(int64_t n, int64_t k) {
    if (k < 0 || k > n) return 0;
    if (k > n - k) k = n - k;
    if ((uint64_t)k >= SIZE_MAX / sizeof(uint64_t)) abort();
    uint64_t *row = calloc((size_t)k + 1, sizeof *row);
    if (!row) abort();
    row[0] = 1;
    for (int64_t i = 1; i <= n; ++i)
        for (int64_t j = i < k ? i : k; j > 0; --j) row[j] += row[j - 1];
    uint64_t answer = row[k];
    free(row);
    return (int64_t)answer;
}

int main(int argc, char **argv) {
    int64_t parameters[2];
    if (!osprey_arguments(argc, argv, 2, parameters)) return 2;
    const int64_t n = parameters[0];
    const int64_t k = parameters[1];
    printf("%lld\n", (long long)binom(n, k));
    return 0;
}
