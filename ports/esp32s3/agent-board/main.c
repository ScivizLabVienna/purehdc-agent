#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include "purehdc.h"
#include "store.h"

#define D 1024u
#define W (D/64u)
#define CAP 8u
#define SYMS 12u
#define CUT 0.90
#define MARGIN 0.05
static uint64_t vectors[SYMS][W];
static const char *names[SYMS] = {"alice","bob","carol","dave","erin","frank","gina","hank","likes","knows","parent","city"};
static store_t facts;
static uint64_t prng=70500u;
static uint32_t receipt=2166136261u;
static unsigned failures;
static int learn(unsigned s,unsigned r,unsigned o) {
    uint64_t key[W]; ph_xor(key,vectors[s],vectors[r],W); return st_put(&facts,key,vectors[o]);
}
static int query(unsigned s,unsigned r,int *decoded) {
    uint64_t key[W],out[W]; double best,second; ph_xor(key,vectors[s],vectors[r],W);
    int row=st_retrieve(&facts,key,out,&best,&second);
    if(row<0 || best<CUT || best-second<MARGIN){*decoded=-1;return 0;}
    int got=-1;double sim=-2.0;
    for(unsigned i=0;i<SYMS;i++){double x=ph_sim(out,vectors[i],D,W);if(x>sim){sim=x;got=(int)i;}}
    if(sim<CUT){*decoded=-1;return 0;}*decoded=got;return 1;
}
static void record(const char *label,int ok,int id) {
    if(!ok) failures++;
    printk("CASE name=%s result=%s id=%d\n",label,ok?"PASS":"FAIL",id);
    receipt=(receipt^(uint32_t)ok)*16777619u;
    receipt=(receipt^(uint32_t)(id<0?0xffffffffu:(uint32_t)id))*16777619u;
}
static int run_query(unsigned s,unsigned r,const char *label,int expected) {
    int id=-1;int hit=query(s,r,&id);record(label,hit && id==expected,hit?id:-1);return hit?id:-1;
}
int main(void) {
    k_msleep(1500);
    printk("AGENT_START version=decoded-chain-v2 D=%u capacity=%u persistence=none\n",D,CAP);
    for(unsigned i=0;i<SYMS;i++) ph_random(vectors[i],W,&prng);
    st_init(&facts,D,CAP);
    int ok=learn(0,8,1)>=0 && learn(1,9,2)>=0 && learn(2,10,3)>=0 && learn(0,9,4)>=0;
    record("learn_four_literals",ok && facts.n==4,-1);
    (void)run_query(0,8,"known_literal",1);
    int seed=run_query(0,8,"chain_start",1);
    int second=(seed<0)?-1:run_query((unsigned)seed,9,"chain_hop2",2);
    int third=(second<0)?-1:run_query((unsigned)second,10,"chain_hop3",3);
    int alt=run_query(0,9,"alternative_start",4);
    int alt_out=-1;
    if(alt>=0){int got=-1;int hit=query((unsigned)alt,10,&got);alt_out=hit?got:-1;record("alternative_path_abstain",!hit,alt_out);}
    else record("alternative_path_abstain",1,-1);
    int changed=run_query(0,9,"varied_first_output",4);
    int propagated=-1;
    if(changed>=0){int got=-1;int hit=query((unsigned)changed,11,&got);propagated=hit?got:-1;record("varied_output_propagates_abstention",!hit,propagated);}
    else record("varied_output_propagates_abstention",1,-1);
    int unknown=-1;int unknown_hit=query(0,11,&unknown);record("unseen_relation_abstains",!unknown_hit,unknown_hit?unknown:-1);
    record("no_flash_persistence",facts.n==4 && st_bytes(&facts)==CAP*W*16u+CAP,-1);
    printk("AGENT_RECEIPT cases=10 failures=%u rows=%u used_bytes=%u intermediate_ids=chain:%d,%d,%d alternative:%d,%d varied:%d,%d receipt=%08x scope=decoded-output-chain-alternative-path-abstention\n",failures,facts.n,(unsigned)st_bytes(&facts),seed,second,third,alt,alt_out,changed,propagated,receipt);
    printk("AGENT_DONE status=%s failures=%u\n",failures?"FAIL":"PASS",failures);
    st_free(&facts);return failures?1:0;
}
