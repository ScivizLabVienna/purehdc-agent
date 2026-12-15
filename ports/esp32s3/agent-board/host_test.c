#include <assert.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "purehdc.h"
#include "store.h"
#define D 1024u
#define W 16u
#define CAP 8u
#define N 12u
#define CUT 0.90
#define MARGIN 0.05
static uint64_t vectors[N][W];
static const char *literal_names[N]={"alice","bob","carol","dave","erin","frank","gina","hank","likes","knows","parent","city"};
static store_t facts;
static int retrieve(unsigned subj,unsigned rel,int *decoded){
 uint64_t key[W],out[W];double best,second;ph_xor(key,vectors[subj],vectors[rel],W);
 int row=st_retrieve(&facts,key,out,&best,&second);
 if(row<0||best<CUT||best-second<MARGIN){*decoded=-1;return 0;}
 int bestid=-1;double sim=-2;for(unsigned i=0;i<N;i++){double x=ph_sim(out,vectors[i],D,W);if(x>sim){sim=x;bestid=(int)i;}}
 if(sim<CUT){*decoded=-1;return 0;}*decoded=bestid;return 1;
}
static void check_id(int got,const char *literal){
 const char *names[N]={"alice","bob","carol","dave","erin","frank","gina","hank","likes","knows","parent","city"};
 int expected=-1;for(int i=0;i<N;i++)if(strcmp(literal,names[i])==0)expected=i;assert(expected>=0&&got==expected);
}
int main(void){
 uint64_t seed=70500;for(unsigned i=0;i<N;i++)ph_random(vectors[i],W,&seed);st_init(&facts,D,CAP);
 const char *s[]={"alice","bob","carol","alice"};
 const char *r[]={"likes","knows","parent","knows"};
 const char *o[]={"bob","carol","dave","erin"};
 const char *names[N]={"alice","bob","carol","dave","erin","frank","gina","hank","likes","knows","parent","city"};
 for(unsigned i=0;i<4;i++){uint64_t k[W];int si=-1,ri=-1,oi=-1;for(int j=0;j<N;j++){if(strcmp(s[i],names[j])==0)si=j;if(strcmp(r[i],names[j])==0)ri=j;if(strcmp(o[i],names[j])==0)oi=j;}assert(si>=0&&ri>=0&&oi>=0);ph_xor(k,vectors[si],vectors[ri],W);assert(st_put(&facts,k,vectors[oi])==(int)i);}
 int id=-1;assert(retrieve(0,8,&id));check_id(id,literal_names[1]);
 int id2=-1;assert(retrieve((unsigned)id,9,&id2));check_id(id2,literal_names[2]);
 int id3=-1;assert(retrieve((unsigned)id2,10,&id3));check_id(id3,literal_names[3]);
 int alt=-1;assert(retrieve(0,9,&alt));check_id(alt,literal_names[4]);
 int propagated=-1;assert(!retrieve((unsigned)alt,11,&propagated));assert(propagated==-1);
 int unseen=-1;assert(!retrieve(0,11,&unseen));assert(unseen==-1);
 assert(facts.n==4&&st_bytes(&facts)==CAP*W*16u+CAP);
 st_free(&facts);puts("CHAIN_HOST_PASS literal_route=alice/likes->bob/knows->carol/parent->dave alternative=alice/knows->erin then abstain unseen_relation=abstain");return 0;
}
