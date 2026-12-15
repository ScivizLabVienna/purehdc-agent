#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <stdint.h>
extern volatile uint32_t output[12];
extern void replay_main(void);
int main(void) {
 k_msleep(1500);
 printk("WITNESS_START suite=TAM-assembly\n");
 replay_main();
 printk("WITNESS_RECEIPT magic=%08x status=%u exhaustive=%u ghosts=%u hits=%u high=%u stale=%u digest=%08x detail=%08x:%08x end=%08x\n", output[0],output[1],output[2],output[3],output[4],output[5],output[7],output[6],output[8],output[9],output[10]);
 if(output[10]==0xfeedc0deu && output[1]==0) printk("WITNESS_DONE status=PASS\n");
 else printk("WITNESS_DONE status=FAIL\n");
 return output[1] ? 1 : 0;
}
