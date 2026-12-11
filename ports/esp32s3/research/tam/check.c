#include <stdint.h>
#include <stddef.h>
static uint32_t records[64], postings[16][2];
static unsigned record_count;
static unsigned pairs[16][16];
static uint32_t revision;
volatile uint32_t output[12] __attribute__((section(".receipt")));
#ifdef HOST_MODEL
static void witness_and64(uint32_t *out,const uint32_t *const *rows,unsigned n,const uint32_t *scope){
    uint32_t a=n?scope[0]:0,b=n?scope[1]:0;
    for(unsigned i=0;i<n;i++){a&=rows[i][0];b&=rows[i][1];}
    out[0]=a;out[1]=b;
}
#else
void witness_and64(uint32_t *,const uint32_t *const *,unsigned,const uint32_t *);
#endif
static void build(const uint32_t scope[2],unsigned f){
    for(unsigned i=0;i<f;i++){
        postings[i][0]=postings[i][1]=0;
        for(unsigned j=0;j<f;j++)pairs[i][j]=0;
    }
    for(unsigned r=0;r<record_count;r++){
        if(((scope[r/32]>>(r%32))&1u)==0)continue;
        for(unsigned i=0;i<f;i++)if(records[r]&(1u<<i)){
            postings[i][r/32]|=1u<<(r%32);
            for(unsigned j=i+1;j<f;j++)if(records[r]&(1u<<j))pairs[i][j]=1;
        }
    }
}
static int check(uint32_t query,const uint32_t scope[2],unsigned f,uint32_t expected_rev,int stale){
    uint32_t out[2]={0,0}, oracle[2]={0,0};
    unsigned n=0, hint=1;
    const uint32_t *rows[16]; rows[0]=NULL;
    for(unsigned i=0;i<f;i++)if(query&(1u<<i)){
        rows[n++]=postings[i];
        for(unsigned j=i+1;j<f;j++)if(query&(1u<<j))hint&=pairs[i][j];
    }
    if(n<2)hint=0;
    if(query)for(unsigned r=0;r<record_count;r++)
        if(((scope[r/32]>>(r%32))&1u) && (query&records[r])==query)
            oracle[r/32]|=1u<<(r%32);
    if(expected_rev==revision)witness_and64(out,rows,n,scope);
    else{
        output[7]++;
        if(!stale)return 0;
        return !(out[0]|out[1]);
    }
    if(out[0]!=oracle[0]||out[1]!=oracle[1]){
        output[8]=out[0];output[9]=oracle[0];
        return 0;
    }
    if(n>=2 && (out[0]||out[1]) && !hint)return 0;
    output[2]++;
    if(hint && !(out[0]|out[1]))output[3]++;
    if(out[0]||out[1])output[4]++;
    if(out[1])output[5]++;
    output[6]=(output[6]^out[0])*16777619u;
    output[6]=(output[6]^out[1])*16777619u;
    return 1;
}
static uint32_t seed=0x9e3779b9u;
static uint32_t next(void){seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;return seed;}
static unsigned cnt(unsigned x){unsigned n=0;while(x){x&=x-1;n++;}return n;}
void replay_main(void){
    output[0]=0x54414d31u;output[1]=0xaaaaaaaau;output[6]=2166136261u;
    record_count=0;
    for(unsigned r=1;r<32;r++)if(cnt(r)==3)records[record_count++]=r;
    for(unsigned s=0;s<1024;s++){
        uint32_t scope[2]={s,0};
        revision=s+1u;build(scope,5);
        for(unsigned q=1;q<32;q++)if(cnt(q)>=2 && !check(q,scope,5,revision,0))goto fail;
    }
    unsigned exhaust=output[2], ghosts=output[3];
    if(exhaust!=26624u||ghosts!=5273u)goto fail;
    record_count=64;
    for(unsigned w=0;w<128;w++){
        uint32_t scope[2]={next(),next()};
        revision=1025+2*w;
        for(unsigned r=0;r<64;r++)records[r]=next()&0xffffu;
        build(scope,16);
        if(!check(0,scope,16,revision,0))goto fail;
        for(unsigned j=0;j<64;j++){
            unsigned q=j%4==0?records[j]:(j%4==1?1u<<(j%16):next()&65535u);
            if(!check(q,scope,16,revision,0)||!check(q,scope,16,revision-1,1))goto fail;
        }
        /* Same revision plus narrower scope exercises final AND separately. */
        const unsigned r=32+(w%32);
        const uint32_t narrow[2]={0,scope[1]&(1u<<(r%32))};
        if(!check(records[r],narrow,16,revision,0))goto fail;
    }
    if(output[7]!=8192)goto fail;
    output[1]=0;goto done;
fail: output[1]=7;
done: output[10]=0xfeedc0deu;
#if defined(__XTENSA__)
    __asm__ volatile("memw" ::: "memory");
#endif
}
#ifdef HOST_MODEL
#include <stdio.h>
int main(void){
    replay_main();
    for(unsigned i=0;i<11;i++)printf("%08x%c",(unsigned)output[i],i==10?'\n':' ');
    return (int)output[1];
}
#endif
