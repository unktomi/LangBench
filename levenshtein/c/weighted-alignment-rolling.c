#include "sequence-input.h"

struct token {
    uint64_t label;
    uint64_t gap;
};

static uint64_t cheaper(uint64_t a, uint64_t b) {
    return a > b ? b : a;
}

/* A single in-place row: before updating row[j], north is its old
 * value and northwest is saved from the previous column.  The edit toll
 * and both gap costs are symmetric, so use the shorter sequence as columns. */
static uint64_t alignment_cost(const struct token *left, size_t n,
                               const struct token *right, size_t m) {
    if (m > n) {
        const struct token *t = left; left = right; right = t;
        size_t z = n; n = m; m = z;
    }
    if (m == SIZE_MAX || m + 1 > SIZE_MAX / sizeof(uint64_t)) exit(1);
    uint64_t *row = malloc((m + 1) * sizeof(*row));
    if (!row) exit(1);
    row[0] = 0;
    for (size_t j = 1; j <= m; ++j) row[j] = row[j-1] + right[j-1].gap;
    for (size_t i = 0; i < n; ++i) {
        uint64_t nw = row[0], west = nw + left[i].gap;
        row[0] = west;
        for (size_t j = 0; j < m; ++j) {
            uint64_t north = row[j+1];
            uint64_t toll = left[i].label == right[j].label ? UINT64_C(0)
                : UINT64_C(2) + (left[i].gap * right[j].gap) % UINT64_C(5);
            west = cheaper(nw + toll, cheaper(north + left[i].gap, west + right[j].gap));
            row[j+1] = west;
            nw = north;
        }
    }
    uint64_t answer = row[m];
    free(row);
    return answer;
}

int main(int argc, char **argv) {
    const char *usage = "usage: weighted-alignment <left-count> [values...] | <left-count> --generate [total-count [seed]]";
    /* Fill this program's own generator defaults before the shared parser. */
    char *filled[5];
    if ((argc == 3 || argc == 4) && strcmp(argv[2], "--generate") == 0) {
        filled[0] = argv[0];
        filled[1] = argv[1];
        filled[2] = argv[2];
        filled[3] = argc == 4 ? argv[3] : "361";
        filled[4] = "43";
        argv = filled;
        argc = 5;
    }
    uint64_t *words;
    size_t length, split;
    if (!sequence_input(argc, argv, "361", &words, &length, &split))
        return bench_usage(usage);

    struct token *tokens = NULL;
    if (length <= SIZE_MAX / sizeof(*tokens) && length)
        tokens = malloc(length * sizeof(*tokens));
    if (length && !tokens) {
        free(words);
        return bench_usage(usage);
    }
    for (size_t i = 0; i < length; ++i) {
        tokens[i].label = words[i] % UINT64_C(4);
        tokens[i].gap = UINT64_C(1) + (words[i] >> 2) % UINT64_C(7);
    }
    free(words);

    const struct token *right = split ? tokens + split : tokens;
    uint64_t answer = alignment_cost(tokens, split, right, length - split);
    printf("%" PRIu64 "\n", answer);
    free(tokens);
    return 0;
}
