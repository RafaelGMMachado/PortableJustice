#include "../include/function_names.h"
extern void FUN_00353bb8(void);
extern void dma_on_channel_done(int);
extern void FUN_00353c08(void);

void FUN_0011afd0(void)
{
    FUN_00353bb8();
    dma_on_channel_done(-1);
    FUN_00353c08();
}
