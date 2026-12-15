#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <stdint.h>
#include <stdbool.h>

extern void replay_main(void);
extern volatile uint32_t output[12];

int main(void)
{
    k_sleep(K_MSEC(1500));
    replay_main();
    bool pass = output[0] == 0x43413230u && output[1] == 0u &&
                output[10] == 0xfeedc0deu;
    static const uint32_t expected[11]={0x43413230,0,0x705c,0x283,0x59,4,10,0xa04a0e42,0x8000,0x999da1ac,0xfeedc0de};
    for (unsigned i = 0; i < 11; ++i) {
        pass = pass && output[i] == expected[i];
        printk("CA_WORD%u %08x\n", i, output[i]);
    }
    k_sleep(K_MSEC(1500));
    printk("CA_DONE status=%s\n", pass ? "PASS" : "FAIL");
    return pass ? 0 : 1;
}
