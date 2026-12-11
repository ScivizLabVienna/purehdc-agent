#include <stdint.h>
static const char *const prefix[10]={
 "10110111001000110100","11101001101111101100","10111011010000111011","11001110111011101100","10111011001100111011",
 "11001110111011101100","10111011001100111011","11001110111011101100","10111011001100111011","11001110111011101100"};
static const char *const rule_string="01011111100100000101111011111100";
volatile uint32_t output[12] __attribute__((section(".receipt")));
static uint32_t seed=0xa4103387u;
static uint32_t rnd(void){seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;return seed;}
static uint32_t binary(const char *s,unsigned n){uint32_t r=0;for(unsigned i=0;i<n;i++)r|=(uint32_t)(s[i]=='1')<<i;return r;}
static unsigned row(uint32_t s,unsigned i){
 unsigned r=0;for(unsigned j=0;j<5;j++)r=2*r+((s>>((i+18+j)%20))&1u);return r;
}
static uint32_t oracle(uint32_t s,uint32_t t){
 uint32_t out=0;for(unsigned i=0;i<20;i++)out|=((t>>row(s,i))&1u)<<i;return out;
}
static uint32_t reverse_rows(uint32_t t){
 uint32_t r=0;for(unsigned i=0;i<32;i++){
  unsigned b=0;for(unsigned j=0;j<5;j++)b=2*b+((i>>j)&1u);
  r|=((t>>i)&1u)<<b;
 }return r;
}
#ifdef HOST_MODEL
static uint32_t ca20(uint32_t x,uint32_t t){
 uint32_t r=0,w=(x<<2)|(x>>18)|((x&3u)<<22);
 for(unsigned i=0;i<20;i++,w>>=1)r|=((t>>(w&31u))&1u)<<i;
 return r;
}
#else
uint32_t ca20(uint32_t,uint32_t);
#endif
static int infer(const uint32_t *s,uint32_t *known,uint32_t *bits){
 *known=0;*bits=0;
 for(unsigned j=0;j<9;j++)for(unsigned i=0;i<20;i++){
  uint32_t m=1u<<row(s[j],i), v=((s[j+1]>>i)&1u)?m:0;
  if((*known&m)&&(*bits&m)!=v)return 0;
  *known|=m;*bits|=v;
 }return 1;
}
static unsigned pop(uint32_t s){unsigned n=0;while(s){s&=s-1;n++;}return n;}
static unsigned consensus(const uint32_t *s,uint32_t want_rule,unsigned appendix){
 uint32_t bits,known;
 if(!infer(s,&known,&bits)||(want_rule&known)!=bits)return 0;
 unsigned unseen=32-pop(known);
 if(appendix&&unseen!=5)return 0;
 if(unseen>10){if(appendix)return 0;output[6]++;return 1;}
 uint32_t futures[4],missing=~known,p=missing;
 volatile uint32_t diff[4]; diff[0]=0;diff[1]=0;diff[2]=0;diff[3]=0;
 unsigned first=1;
 do{
  uint32_t table=bits|p, rev=reverse_rows(table);
  uint32_t e=s[9],a=s[9];
  for(unsigned k=0;k<4;k++){
   e=oracle(e,table);a=ca20(a,rev);
   output[2]++;
   if(e!=a)return 0;
   if(first)futures[k]=e;else diff[k]|=futures[k]^e;
  }
  first=0;
  if(!p)break;
  p=(p-1)&missing;
 }while(1);
 uint32_t true_state=s[9];
 for(unsigned k=0;k<4;k++){
  true_state=oracle(true_state,want_rule);
  if(!diff[k]){
   if(futures[k]!=true_state)return 0;
   output[3]++;
   output[9]+=(1u<<(k*8)); /* reach count may carry; separate raw log counter below is capped at 256 */
  }else output[4]++;
  if(appendix){
    uint32_t published=binary(prefix[(k%2==0)?8:9],20);
    if(diff[k]||futures[k]!=published)return 0;
    output[5]++;
  }
  output[7]=(output[7]^futures[k]^diff[k])*16777619u;
 }
 return 1;
}
void replay_main(void){
 output[0]=0x43413230u;output[1]=0xaaaaaaaau;output[7]=2166136261u;
 uint32_t obs[10];
 for(unsigned t=0;t<10;t++)obs[t]=binary(prefix[t],20);
 if(!consensus(obs,binary(rule_string,32),1))goto fail;
 for(unsigned test=0;test<192;test++){
  uint32_t table=rnd(),state=rnd()&0xfffffu;
  obs[0]=state;
  for(unsigned i=1;i<10;i++)obs[i]=oracle(obs[i-1],table);
  if(!consensus(obs,table,0))goto fail;
 }
 for(unsigned i=0;i<32768;i++){
  uint32_t state=rnd()&0xfffffu, table=rnd();
  if(oracle(state,table)!=ca20(state,reverse_rows(table)))goto fail;
  output[8]++;
 }
 output[1]=0;goto done;
fail: output[1]=7;
done: output[10]=0xfeedc0de;
#if defined(__XTENSA__)
 __asm__ volatile("memw" ::: "memory");
#endif
}
#ifdef HOST_MODEL
#include <stdio.h>
int main(void){replay_main();for(unsigned i=0;i<11;i++)printf("%08x%c",(unsigned)output[i],i==10?'\n':' ');return (int)output[1];}
#endif
