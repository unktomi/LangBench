#include "sequence-input.h"

struct token {
    uint64_t label;
    uint64_t gap;
};

static uint64_t cheaper(uint64_t a, uint64_t b) {
    return a > b ? b : a;
}

static uint64_t alignment_cost(const struct token *left, size_t n,
                               const struct token *right, size_t m) {
    if (m == SIZE_MAX || m+1 > SIZE_MAX/sizeof(uint64_t)) exit(1);
    uint64_t *previous=malloc((m+1)*sizeof *previous);
    uint64_t *current=malloc((m+1)*sizeof *current);
    if (!previous || !current) { free(previous); free(current); exit(1); }
    previous[0]=0;
    for (size_t j=1;j<=m;++j) previous[j]=previous[j-1]+right[j-1].gap;
    for (size_t i=1;i<=n;++i) {
        current[0]=previous[0]+left[i-1].gap;
        for (size_t j=1;j<=m;++j) {
            const struct token a=left[i-1],b=right[j-1];
            uint64_t toll=a.label==b.label?0:2+(a.gap*b.gap)%5;
            current[j]=cheaper(previous[j-1]+toll,
                cheaper(previous[j]+a.gap,current[j-1]+b.gap));
        }
        uint64_t *tmp=previous;previous=current;current=tmp;
    }
    uint64_t answer=previous[m];
    free(previous);free(current);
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
