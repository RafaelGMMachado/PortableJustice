#include "../include/function_names.h"
#include "../include/common.h"

extern void dma_on_channel_done(s32);

/* sync + ei: religa as interrupcoes do EE; sem equivalente em C fora do PS2. */
static inline void enable_interrupts(void)
{
#ifdef __mips__
    asm volatile("sync");
    asm volatile("ei");
#endif
}

s32 FUN_0011af28(void)
{
    dma_on_channel_done(-2);
    enable_interrupts();
    return 1;
}
