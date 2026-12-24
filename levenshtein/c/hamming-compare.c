#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
extern uint64_t hammingCutEndpointBytes(void *,uint64_t,uint32_t,uint32_t,uint32_t,uint32_t,uint32_t);
typedef uint64_t (*observer)(void *,uint64_t,uint32_t,uint32_t,uint32_t,uint32_t,uint32_t);
static uint64_t scalar_reference(void *memory,uint64_t bytes,uint32_t x,uint32_t n,uint32_t y,uint32_t m,uint32_t out){
 unsigned char *a=memory;
 if((uint64_t)x+n>bytes||(uint64_t)y+m>bytes)abort();
 if(n!=m)return 0;
 if((uint64_t)out+16>bytes)abort();
 const unsigned char *left=a+x,*right=a+y;
 unsigned score=0;
 for(uint32_t i=0;i<n;i++)score+=left[i]!=right[i];
 uint32_t result[4]={score?1u:0u,score?1u:0u,(uint32_t)score,0};
 memcpy(a+out,result,sizeof result);return 1;
}
extern uint64_t fastHamming(void *,uint64_t,uint32_t,uint32_t,uint32_t,uint32_t,uint32_t);
static observer volatile entries[3]={scalar_reference,hammingCutEndpointBytes,fastHamming};
static double sec(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+t.tv_nsec*1e-9;}
int main(int argc,char **argv){
 const uint32_t n=argc>1?(uint32_t)strtoul(argv[1],0,10):8u*1024u*1024u,reps=argc>2?(uint32_t)strtoul(argv[2],0,10):32;
 const uint32_t x=7,y=x+n+17,out=y+n+19;const uint64_t bytes=((uint64_t)out+16+65535)&~UINT64_C(65535);
 if(bytes>UINT32_MAX||n==0||reps==0)return 3;
 unsigned char *a=malloc(bytes);if(!a)return 4;
 uint32_t expect=0;
 for(uint32_t i=0;i<n;i++){uint8_t v=(uint8_t)((i*17u)^(i>>11));a[x+i]=v;a[y+i]=(uint8_t)(v^(i%5==0?255:0));expect+=a[x+i]!=a[y+i];}
 for(unsigned w=0;w<3;w++){
  uint64_t tag=entries[w](a,bytes,x,n,y,n,out);uint32_t got[4];memcpy(got,a+out,16);
  if(tag!=1||got[0]!=(expect?1u:0u)||got[1]!=(expect?1u:0u)||got[2]!=expect||got[3])return 5;
 }
 for(unsigned round=0;round<9;round++){
  double times[3];uint64_t check[3]={0,0,0};
  for(unsigned leg=0;leg<3;leg++){
   unsigned w=(leg+round)%3;double before=sec();
   for(uint32_t r=0;r<reps;r++){
    uint64_t tag=entries[w](a,bytes,x,n,y,n,out);uint32_t v;memcpy(&v,a+out+8,4);check[w]+=v+tag;
   }
   times[w]=(sec()-before)*1e3;
  }
  if(check[0]!=(uint64_t)(expect+1)*reps||check[1]!=check[0]||check[2]!=check[0])return 6;
  printf("%.6f %.6f %.6f %llu\n",times[0],times[1],times[2],(unsigned long long)check[0]);
 }
 free(a);return 0;
}
