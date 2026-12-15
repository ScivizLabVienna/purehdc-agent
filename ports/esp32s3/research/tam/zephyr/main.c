#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <stdint.h>
#define N 64u
#define F 16u
#define Q 256u
#define ROUNDS 30u
typedef struct { uint32_t lo,hi; } bits;
typedef struct { uint32_t features; } rec;
static rec records[N]; static bits post[F]; static uint8_t pair[F][F]; static volatile uint32_t sink;
static uint32_t query(unsigned i){return i==0?0u:i==1?1u:i==2?3u:i==3?0x80000000u:i==4?0x00010000u:1u+((i*4051u+17u)%65535u);}
static bits oracle(uint32_t q,bits scope){bits o={0,0};if(!q)return o;for(unsigned r=0;r<N;r++){uint32_t b=1u<<(r&31u);if(((r<32?scope.lo:scope.hi)&b)&&((records[r].features&q)==q)){if(r<32)o.lo|=b;else o.hi|=b;}}return o;}
static void build(bits scope,unsigned pairs){for(unsigned f=0;f<F;f++){post[f]=(bits){0,0};if(pairs)for(unsigned g=0;g<F;g++)pair[f][g]=0;}for(unsigned r=0;r<N;r++){uint32_t b=1u<<(r&31u);if(!((r<32?scope.lo:scope.hi)&b))continue;for(unsigned f=0;f<F;f++)if(records[r].features&(1u<<f)){if(r<32)post[f].lo|=b;else post[f].hi|=b;if(pairs)for(unsigned g=f+1;g<F;g++)if(records[r].features&(1u<<g))pair[f][g]=1;}}}
static bits direct(uint32_t q,bits s){bits o={0,0};if(!q)return o;for(unsigned r=0;r<N;r++){uint32_t b=1u<<(r&31u);if(((r<32?s.lo:s.hi)&b)&&((records[r].features&q)==q)){if(r<32)o.lo|=b;else o.hi|=b;}}return o;}
static bits posting(uint32_t q,bits s){bits o=s;if((q>>16)||!q)return(bits){0,0};for(unsigned f=0;f<F;f++)if(q&(1u<<f)){o.lo&=post[f].lo;o.hi&=post[f].hi;}return o;}
static bits proposal(uint32_t q,bits s){if(q>>16)return(bits){0,0};unsigned possible=1;for(unsigned f=0;f<F;f++)if(q&(1u<<f))for(unsigned g=f+1;g<F;g++)if(q&(1u<<g))possible&=pair[f][g];if(__builtin_popcount(q)>1&&!possible)return(bits){0,0};bits o={0,0};unsigned first=1;if(!q)return o;for(unsigned f=0;f<F;f++)if(q&(1u<<f)){if(first){o=post[f];first=0;}else{o.lo&=post[f].lo;o.hi&=post[f].hi;}}o.lo&=s.lo;o.hi&=s.hi;return o;}
static uint32_t receipt_oracle(bits s){uint32_t h=2166136261u;for(unsigned i=0;i<Q;i++){bits o=oracle(query(i),s);h=(h^o.lo)*16777619u;h=(h^o.hi)*16777619u;}return h;}
static uint32_t run(unsigned m,bits s,uint32_t expected){uint32_t h=2166136261u;for(unsigned i=0;i<Q;i++){uint32_t q=query(i);bits got=m==0?direct(q,s):m==1?posting(q,s):proposal(q,s);h=(h^got.lo)*16777619u;h=(h^got.hi)*16777619u;}sink=h;return h==expected?h:0;}
static const unsigned char orders[6][3]={{0,1,2},{0,2,1},{1,0,2},{1,2,0},{2,0,1},{2,1,0}};
static const char* names[3]={"direct","posting","proposal_exact"};
int main(void){k_msleep(1500);bits scope={UINT32_MAX,UINT32_MAX};for(unsigned r=0;r<N;r++){uint32_t x=0x9e3779b9u^(r*0x85ebca6bu);x^=x<<13;x^=x>>17;x^=x<<5;records[r].features=x&0xffffu;}build(scope,1);for(unsigned i=0;i<Q;i++){uint32_t q=query(i);bits w=oracle(q,scope),p=posting(q,scope),v=proposal(q,scope);if(w.lo!=p.lo||w.hi!=p.hi||w.lo!=v.lo||w.hi!=v.hi){printk("TAM_FAIL preflight i=%u\n",i);return 1;}}uint32_t expected=receipt_oracle(scope);printk("TAM_LEDGER rec=%u post=%u pair=%u common=%u incremental_direct=0 incremental_posting=%u incremental_proposal=%u stack=%u\n",(unsigned)sizeof(records),(unsigned)sizeof(post),(unsigned)sizeof(pair),(unsigned)(sizeof(records)+sizeof(scope)),(unsigned)sizeof(post),(unsigned)(sizeof(post)+sizeof(pair)),(unsigned)CONFIG_MAIN_STACK_SIZE); printk("TAM_READY records=%u features=%u queries=%u independent_receipt=%08x timer_hz=%u\n",N,F,Q,expected,sys_clock_hw_cycles_per_sec());for(unsigned round=0;round<ROUNDS;round++){uint32_t st[3],qt[3],rc[3];for(unsigned slot=0;slot<3;slot++){unsigned m=orders[round%6][slot];uint32_t t=k_cycle_get_32();if(m)build(scope,m==2);st[m]=k_cycle_get_32()-t;t=k_cycle_get_32();rc[m]=run(m,scope,expected);qt[m]=k_cycle_get_32()-t;if(!rc[m]||!qt[m]){printk("TAM_FAIL round=%u method=%s expected=%08x actual=%08x\n",round,names[m],expected,rc[m]);return 1;}}for(unsigned slot=0;slot<3;slot++){unsigned m=orders[round%6][slot];printk("TAM_BATCH round=%u slot=%u method=%s scans=%u setup_cycles=%u query_cycles=%u allin_cycles=%u independent_receipt=%08x\n",round,slot,names[m],Q,st[m],qt[m],st[m]+qt[m],rc[m]);}k_msleep(20);}printk("TAM_PASS rounds=%u methods=3 oracle=scalar\n",ROUNDS);}
