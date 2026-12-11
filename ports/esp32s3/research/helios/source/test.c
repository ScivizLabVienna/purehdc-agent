#include <stdint.h>
static uint32_t votes[31], masks[2];
volatile uint32_t output[12] __attribute__((section(".receipt")));
static uint32_t state=0xcebba721;
static uint32_t rng(void){state^=state<<13;state^=state>>17;state^=state<<5;return state;}
#ifdef HOST
static int bundle(const uint32_t *p,unsigned n,uint32_t out[2]){
 if(n<1||n>31)return 1;
 uint32_t planes[5]={0};
 for(unsigned i=0;i<n;++i){uint32_t x=p[i];for(unsigned j=0;j<5;++j){uint32_t c=planes[j]&x;planes[j]^=x;x=c;}}
 uint32_t a=0,b=~UINT32_C(0);unsigned t=n/2;
 for(unsigned j=0;j<5;++j)if(t&(1u<<j)){a&=planes[j];b&=planes[j];}else{a|=planes[j];b&=~planes[j];}
 out[0]=a;out[1]=(n&1)?0:b;return 0;
}
#else
int bundle(const uint32_t *,unsigned,uint32_t [2]);
#endif
static int check(unsigned n){
 uint32_t a=0,b=0;
 for(unsigned j=0;j<32;++j){
  unsigned c=0;
  for(unsigned i=0;i<n;++i)c+=(votes[i]>>j)&1u;
  if(c*2>n)a|=UINT32_C(1)<<j;
  if(c*2==n)b|=UINT32_C(1)<<j;
 }
 ++output[2];
 if(bundle(votes,n,masks)||masks[0]!=a||masks[1]!=b){
  output[3]=n;output[4]=a;output[5]=b;output[6]=masks[0];output[7]=masks[1];return 0;
 }
 output[8]=(output[8]^a)*16777619u;
 output[8]=(output[8]^b)*16777619u;
 return 1;
}
void replay_main(void){
 output[0]=0x42554e44u;output[1]=7;output[8]=2166136261u;
 masks[0]=0x1234; masks[1]=0x5678;
 if(bundle(votes,0,masks)!=1||bundle(votes,32,masks)!=1||bundle(votes,~0u,masks)!=1||masks[0]!=0x1234||masks[1]!=0x5678)goto done;
 for(unsigned n=1;n<=15;++n)
  for(unsigned start=0;start<(1u<<n);start+=32){
   for(unsigned i=0;i<n;++i){
    votes[i]=0;for(unsigned j=0;j<32;++j)votes[i]|=((start+j)>>i&1u)<<j;
   }
   if(!check(n))goto done;
  }
 for(unsigned n=16;n<=31;++n){
  for(unsigned i=0;i<n;++i)votes[i]=~0u;
  if(!check(n))goto done;
  for(unsigned i=0;i<n;++i)votes[i]=i<n/2?~0u:0;
  if(!check(n))goto done;
  for(unsigned q=0;q<512;++q){
   for(unsigned i=0;i<n;++i)votes[i]=rng();
   if(!check(n))goto done;
  }
 }
 output[1]=0;
 done: output[9]=0xfeedc0de;
}
#ifdef HOST
#include <stdio.h>
int main(void){replay_main();for(unsigned i=0;i<10;++i)printf("%08x%c",(unsigned)output[i],i==9?'\n':' ');return (int)output[1];}
#endif
