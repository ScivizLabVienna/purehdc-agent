#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/storage/flash_map.h>
#include <zephyr/drivers/uart.h>
/* Single-write raw snapshot: recovery never mounts a writable filesystem. */
#include <stdint.h>
#include <string.h>
#include <stddef.h>
#include "purehdc.h"
#include "store.h"
#define D 1024u
#define W (D/64u)
#define CAP 8u
#define SYMS 12u
#define CUT 0.90
#define MARGIN 0.05
#define MAGIC 0x50484443u
#define DATASET 0x20261217u
#define NVS_ID 1u
#define ARM_WORD "ARM_WRITE"
#define NVS_SECTOR 4096u
#define NVS_SECTORS 8u
struct persist_record { uint32_t magic,version,dataset,d,cap,rows,payload_bytes,checksum; uint64_t keys[CAP][W]; uint64_t vals[CAP][W]; uint8_t used[CAP]; };
static uint64_t vectors[SYMS][W]; static store_t facts;  static uint64_t prng=70500; static unsigned failures; 
static uint32_t crc32(const uint8_t *p,size_t n){uint32_t c=~0u;while(n--){c^=*p++;for(unsigned i=0;i<8;i++)c=(c>>1)^((0u-(c&1u))&0xedb88320u);}return ~c;}
static uint32_t record_crc(const struct persist_record*r){uint32_t c=crc32((const uint8_t*)r,offsetof(struct persist_record,checksum));c^=crc32((const uint8_t*)r->keys,sizeof(r->keys));c^=crc32((const uint8_t*)r->vals,sizeof(r->vals));c^=crc32((const uint8_t*)r->used,sizeof(r->used));return c;}
static int learn(unsigned s,unsigned r,unsigned o){uint64_t k[W];ph_xor(k,vectors[s],vectors[r],W);return st_put(&facts,k,vectors[o]);}
static int query(unsigned s,unsigned r,int *decoded){uint64_t k[W],out[W];double b,s2;ph_xor(k,vectors[s],vectors[r],W);int row=st_retrieve(&facts,k,out,&b,&s2);if(row<0||b<CUT||b-s2<MARGIN){*decoded=-1;return 0;}int id=-1;double sim=-2;for(unsigned i=0;i<SYMS;i++){double x=ph_sim(out,vectors[i],D,W);if(x>sim){sim=x;id=i;}}if(sim<CUT){*decoded=-1;return 0;}*decoded=id;return 1;}
static void check(const char *n,int ok,int id){printk("CASE name=%s result=%s id=%d\n",n,ok?"PASS":"FAIL",id);if(!ok)failures++;}
static int query_case(unsigned s,unsigned r,const char*n,int expected){int id=-1,hit=query(s,r,&id);check(n,hit&&id==expected,hit?id:-1);return hit?id:-1;}
static int snapshot(struct persist_record *r){memset(r,0,sizeof(*r));r->magic=MAGIC;r->version=1;r->dataset=DATASET;r->d=D;r->cap=CAP;r->rows=facts.n;r->payload_bytes=sizeof(r->keys)+sizeof(r->vals)+sizeof(r->used);memcpy(r->keys,facts.keys,sizeof(r->keys));memcpy(r->vals,facts.vals,sizeof(r->vals));memcpy(r->used,facts.used,sizeof(r->used));r->checksum=record_crc(r);return 0;}
static int validate(const struct persist_record*r){if(r->magic!=MAGIC||r->version!=1||r->dataset!=DATASET||r->d!=D||r->cap!=CAP||r->rows!=4||r->payload_bytes!=sizeof(r->keys)+sizeof(r->vals)+sizeof(r->used)||r->checksum!=record_crc(r))return -1;unsigned n=0;for(unsigned i=0;i<CAP;i++){if(r->used[i])n++;else for(unsigned j=0;j<W;j++)if(r->keys[i][j]||r->vals[i][j])return -1;}return n==r->rows?0:-1;}
static int arm_command(void){const struct device *dev=DEVICE_DT_GET(DT_CHOSEN(zephyr_console));char b[32];size_t n=0;while(n+1<sizeof(b)){unsigned char c;int rc=uart_poll_in(dev,&c);if(rc<0){k_sleep(K_MSEC(10));continue;}if(c=='\n'||c=='\r')break;b[n++]=(char)c;}b[n]=0;return strcmp(b,ARM_WORD)==0;}
static void run_recovery(struct persist_record*r){if(validate(r)){printk("PERSIST_REJECT corrupt_or_missing; no_write\n");failures++;return;}store_t recovered;st_init(&recovered,D,CAP);recovered.n=r->rows;memcpy(recovered.keys,r->keys,sizeof(r->keys));memcpy(recovered.vals,r->vals,sizeof(r->vals));memcpy(recovered.used,r->used,sizeof(r->used));facts=recovered;printk("PERSIST_RECOVERY rows=%u mode=read_only\n",facts.n);int a=query_case(0,8,"restored_known",1);int b=a<0?-1:query_case((unsigned)a,9,"restored_chain_hop2",2);int c=b<0?-1:query_case((unsigned)b,10,"restored_chain_hop3",3);int alt=query_case(0,9,"restored_alternative",4);int z=-1,h=query(alt<0?0:(unsigned)alt,10,&z);check("restored_alternative_abstain",!h,h?z:-1);z=-1;h=query(0,11,&z);check("restored_unseen_abstain",!h,h?z:-1);}
BUILD_ASSERT(FIXED_PARTITION_OFFSET(storage_partition)==0x3b0000);
#define TRIAL_OFF 0x2f000u
BUILD_ASSERT(FIXED_PARTITION_SIZE(storage_partition)>=TRIAL_OFF+4096);
int main(void){
 k_msleep(1500); const struct flash_area *a; static struct persist_record r; uint8_t block[128]; int blank=1;
 if(flash_area_open(FIXED_PARTITION_ID(storage_partition),&a))return 1;
 for(unsigned off=0;off<4096;off+=sizeof(block)){if(flash_area_read(a,TRIAL_OFF+off,block,sizeof(block)))return 1;for(unsigned i=0;i<sizeof(block);i++)if(block[i]!=255)blank=0;}
 for(unsigned i=0;i<SYMS;i++)ph_random(vectors[i],W,&prng);
 if(blank){printk("PERSIST_EMPTY waiting ARM_WRITE\n");if(!arm_command())return 1;
 st_init(&facts,D,CAP);if(learn(0,8,1)<0||learn(1,9,2)<0||learn(2,10,3)<0||learn(0,9,4)<0)return 1;
 snapshot(&r); if(validate(&r)||flash_area_write(a,TRIAL_OFF,&r,sizeof(r)))return 1;st_free(&facts);}
 if(flash_area_read(a,TRIAL_OFF,&r,sizeof(r)))return 1;run_recovery(&r);
 printk("PERSIST_DONE mode=%s failures=%u\n",blank?"save":"recover",failures);return failures?1:0;
}
