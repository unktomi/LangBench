#include "sequence-input.h"

static uint64_t embedding_pairs(const uint64_t *left, size_t n,
                                const uint64_t *right, size_t m) {
    const uint64_t modulus = UINT64_C(65521);
    if (m > n) {
        const uint64_t *tmp = left; left = right; right = tmp;
        size_t len = n; n = m; m = len;
    }
    if (m == SIZE_MAX || m + 1 > SIZE_MAX / sizeof(uint64_t)) exit(1);
    uint64_t *row = malloc((m+1)*sizeof *row);
    if (!row) exit(1);
    for (size_t j=0; j<=m; ++j) row[j]=1;
    for (size_t i=0; i<n; ++i) {
        uint64_t diagonal=1;
        for (size_t j=1; j<=m; ++j) {
            uint64_t above=row[j];
            uint64_t count=above+row[j-1];
            if (left[i]!=right[j-1]) count+=modulus-diagonal;
            row[j]=count%modulus;
            diagonal=above;
        }
    }
    uint64_t answer=row[m];
    free(row);
    return answer;
}

int main(int argc, char **argv) {
    uint64_t *words;
    size_t length, split;
    if (!sequence_input(argc, argv, "400", &words, &length, &split))
        return bench_usage("usage: embedding-pairs <left-count> [values...] | <left-count> --generate [total-count [seed]]");
    if (argc > 2 && strcmp(argv[2], "--generate") == 0)
        for (size_t i = 0; i < length; ++i) words[i] %= UINT64_C(4);

    const uint64_t *right = split ? words + split : words;
    uint64_t answer = embedding_pairs(words, split, right, length - split);
    printf("%" PRIu64 "\n", answer);
    free(words);
    return 0;
}
