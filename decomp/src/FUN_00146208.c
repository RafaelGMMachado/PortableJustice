/* Abre os canais de DMA 2 (GIF), 0 (VIF0) e 1 (VIF1) e liga o "tag transfer" (TTE) dos VIFs.
   Nomes são hipóteses. */
#include "../include/function_names.h"
typedef int s32; typedef unsigned int u32;

typedef s32 DmaChan;   /* começa pelo CHCR */
#define EE32(a) (*(volatile u32 *)(__PTRDIFF_TYPE__)(a))
#define D_STAT_PCR EE32(0x1000E020)

extern DmaChan *D_003FAA8C;   /* GIF */
extern DmaChan *D_003FAA90;   /* VIF0 */
extern DmaChan *D_003FAA94;   /* VIF1 */
extern DmaChan *FUN_0034a540(s32 id);
extern s32 FlushCache(s32 op);

void dma_open_channels(void)
{
    DmaChan *gif, *vif0, *vif1;

    gif = FUN_0034a540(2);
    D_003FAA8C = gif;
    *gif &= ~0x40;
    vif0 = FUN_0034a540(0);
    D_003FAA90 = vif0;
    *vif0 |= 0x40;
    FlushCache(0);
    vif1 = FUN_0034a540(1);
    D_003FAA94 = vif1;
    *vif1 |= 0x40;
    FlushCache(0);
    D_STAT_PCR = 0x100;
}
