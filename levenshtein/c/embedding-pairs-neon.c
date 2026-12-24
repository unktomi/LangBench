#include "sequence-input.h"
#include <arm_neon.h>
#define P UINT32_C(65521)
static inline uint32_t reduce(uint32_t x) {
    x = (x & 65535) + 15*(x>>16);
    return x >= P ? x-P : x;
}
static inline uint32x4_t reduce4(uint32x4_t x) {
    uint32x4_t mask=vdupq_n_u32(65535), p=vdupq_n_u32(P);
    x=vmlaq_n_u32(vandq_u32(x,mask),vshrq_n_u32(x,16),15);
    return vsubq_u32(x,vandq_u32(vcgeq_u32(x,p),p));
}
static inline uint32x4_t prefix(uint32x4_t v) {
    const uint32x4_t zero=vdupq_n_u32(0);
    v=vaddq_u32(v,vextq_u32(zero,v,3));
    return vaddq_u32(v,vextq_u32(zero,v,2));
}
/* Let F(i,j) count pairs including the empty embedding. Subtracting the
 * previous row gives D(i,j)=D(i,j-1)+[a_i=b_j] F(i-1,j-1) (mod P).
 * Thus a lane-local inclusive prefix scan accumulates matching previous
 * diagonals and the row is updated by adding that difference. No quadratic
 * table is required. Each vector uses four uint32 lanes (the native 128-bit
 * register width); the incoming scalar prefix is bounded modulo P at strip
 * boundaries. 4096 terms times (P-1), plus one old value and one carry,
 * stay below 2^29, and 2^16=15 mod P makes the single fold less than 2P.
 */
static uint64_t embedding_pairs(const uint64_t *left,size_t n,const uint64_t *right,size_t m) {
    if (!n || !m) return 1;
    if (n < m) { const uint64_t *q=left;left=right;right=q;size_t k=n;n=m;m=k; }
    uint32_t stack[257];
    uint32_t *r=m<257 ? stack : malloc((m+1)*sizeof(*r));
    if (!r) { fputs("out of memory\n",stderr); exit(1); }
    for(size_t j=0;j<=m;++j) r[j]=1;
    for(size_t i=0;i<n;++i) {
        uint32_t d=0;
        uint32_t diag=1;
        size_t j=0;
        if (m>=12) {
            uint64x2_t symbol=vdupq_n_u64(left[i]);
            // process in bounded strips of at most 4096 values so one base-65536 fold suffices.
            while (j+4<=m) {
                size_t end=j+((m-j<4096?m-j:4096)&~(size_t)3);
                uint32x4_t carry=vdupq_n_u32(d);
                uint32x4_t previous=vdupq_n_u32(diag);
                for(;j<end;j+=4) {
                    uint64x2_t a=vceqq_u64(vld1q_u64(right+j),symbol);
                    uint64x2_t b=vceqq_u64(vld1q_u64(right+j+2),symbol);
                    uint32x4_t match=vcombine_u32(vmovn_u64(a),vmovn_u64(b));
                    uint32x4_t prev=vld1q_u32(r+j+1);
                    uint32x4_t before=vextq_u32(previous,prev,3);
                    previous=prev;
                    uint32x4_t sums=vaddq_u32(prefix(vandq_u32(before,match)),carry);
                    carry=vdupq_laneq_u32(sums,3);
                    vst1q_u32(r+j+1,reduce4(vaddq_u32(prev,sums)));
                }
                if (j<m) {
                    d=vgetq_lane_u32(carry,0)%P;
                    diag=vgetq_lane_u32(previous,3);
                }
            }
        }
        for(;j<m;++j) {
            uint32_t prev=r[j+1];
            if(left[i]==right[j]) d=reduce(d+diag);
            r[j+1]=reduce(prev+d);
            diag=prev;
        }
    }
    uint32_t answer=r[m];
    if (r!=stack) free(r);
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
