#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <arm_neon.h>

uint64_t fastHamming(void *memory,uint64_t bytes,uint32_t x,uint32_t n,uint32_t y,uint32_t m,uint32_t out) {
    unsigned char *a=memory;
    if((uint64_t)x+n>bytes||(uint64_t)y+m>bytes)abort();
    if(n!=m)return 0;
    if((uint64_t)out+16>bytes)abort();
    const uint8_t *left=a+x,*right=a+y;
    uint32_t score=0,i=0;
    /* Each lane accumulates at most UINT8_MAX mismatch bits.  Widen
       before reducing; no byte-counter overflow and no partial reads. */
    while(n-i>=16) {
        uint32_t vectors=(n-i)/16;
        if(vectors>UINT8_MAX) vectors=UINT8_MAX;
        uint8x16_t acc=vdupq_n_u8(0);
        for(uint32_t k=0;k<vectors;++k,i+=16) {
            uint8x16_t mismatch=vmvnq_u8(vceqq_u8(vld1q_u8(left+i),vld1q_u8(right+i)));
            acc=vsubq_u8(acc,mismatch);
        }
        score+=vaddlvq_u8(acc);
    }
    for(;i<n;++i)score+=left[i]!=right[i];
    uint32_t result[4]={score?1u:0u,score?1u:0u,score,0};
    memcpy(a+out,result,sizeof result);
    return 1;
}
