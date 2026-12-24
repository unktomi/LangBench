#include "sequence-input.h"

/* A bit in s marks an increment of the LCS length along the pattern.
 * For a new text symbol, matching positions and existing increments give x;
 * the shifted old frontier marks the first admissible position after each
 * increment. Subtraction propagates these marks to the next candidate;
 * x & ~(x-y) retains the first position for each attainable length.
 * Multiword subtraction has an exact borrow chain; no padding bit can be set
 * because x contains only real pattern positions.
 */
static size_t lcs(const uint64_t *a, size_t n, const uint64_t *b, size_t m) {
    if (!n || !m) return 0;
    if (n > m) { const uint64_t *t = a; a = b; b = t; size_t k=n; n=m; m=k; }
    if (n <= 64) {
        uint64_t masks[4] = {0};
        for (size_t i=0; i<n; ++i) masks[a[i]] |= UINT64_C(1)<<i;
        uint64_t s=0;
        for (size_t j=0; j<m; ++j) {
            uint64_t x = s | masks[b[j]], y=(s<<1)|1;
            s=x & ~(x-y);
        }
        return __builtin_popcountll(s);
    }
    size_t k=(n+63)/64;
    uint64_t *mem=calloc(5*k,sizeof(uint64_t));
    if (!mem) { fputs("out of memory\n", stderr); exit(1); }
    for (size_t i=0; i<n; ++i) mem[a[i]*k+i/64] |= UINT64_C(1)<<(i%64);
    uint64_t *s=mem+4*k;
    for (size_t j=0; j<m; ++j) {
        const uint64_t *p=mem+b[j]*k;
        uint64_t c=1, borrow=0;
        for (size_t i=0; i<k; ++i) {
            uint64_t old=s[i], x=old|p[i], y=(old<<1)|c;
            c=old>>63;
            uint64_t d, z;
            unsigned b0=__builtin_sub_overflow(x,y,&d);
            unsigned b1=__builtin_sub_overflow(d,borrow,&z);
            borrow=b0|b1;
            s[i]=x&~z;
        }
    }
    size_t answer=0;
    for (size_t i=0; i<k; ++i) answer+=__builtin_popcountll(s[i]);
    free(mem);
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
