#include "sequence-input.h"

static size_t lcs(const uint64_t *left, size_t n, const uint64_t *right, size_t m) {
    if (m > n) {
        const uint64_t *tmp = left; left = right; right = tmp;
        size_t len = n; n = m; m = len;
    }
    if (m == SIZE_MAX || m + 1 > SIZE_MAX / sizeof(size_t)) exit(1);
    size_t *row = calloc(m+1, sizeof *row);
    if (!row) exit(1);
    for (size_t i = 0; i < n; ++i) {
        size_t diagonal = 0;
        for (size_t j = 1; j <= m; ++j) {
            size_t above = row[j];
            row[j] = left[i] == right[j-1] ? diagonal+1 :
                (above > row[j-1] ? above : row[j-1]);
            diagonal = above;
        }
    }
    size_t answer = row[m];
    free(row);
    return answer;
}

int main(int argc, char **argv) {
    uint64_t *words;
    size_t length, split;
    if (!sequence_input(argc, argv, "400", &words, &length, &split))
        return bench_usage("usage: lcs <left-count> [values...] | lcs <left-count> --generate [count [seed]]");
    for (size_t i = 0; i < length; ++i) words[i] %= 4;
    size_t answer = length ? lcs(words, split, words + split, length - split) : 0;
    printf("%zu\n", answer);
    free(words);
    return 0;
}
