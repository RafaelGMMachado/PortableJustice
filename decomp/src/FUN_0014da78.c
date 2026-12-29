#include "../include/function_names.h"
#include "../include/common.h"

extern s32 FUN_0019c1a0(s32);
extern s32 FUN_0019c1c8(s32);
extern s32 text_set_clip(s32, s32, s32, s32);
extern s32 dma_list_add(void *, s32, s32, s32, s32);
extern s32 D_003FAB14;
extern s32 D_003FAB08;
extern u16 D_003FAB0C;
extern s16 *D_003FAB00;
extern u16 *D_003FAB04;
extern void *D_003FAAFC;
extern s32 D_003FAB18;
extern void *D_003FAA68;
extern void *D_00572860[];

void text_batch_end(void)
{
    s32 temp_s0;
    s32 v;
    s64 t;
    void *old;
    void *p1;

    if (D_003FAB14 != 0) {
        temp_s0 = FUN_0019c1a0(0x280);
        text_set_clip(0, 0, temp_s0, FUN_0019c1c8(0x1E0));
    }
    *D_003FAB00 = D_003FAB0C + (D_003FAB08 * 2);
    *D_003FAB04 += D_003FAB08 * 2;

    p1 = D_00572860[1];
    v = (((s32)((char *)D_00572860[0] - (char *)p1)) >> 3) - 2;
    v = (v >> 1) | 0x10000000;
    *(s64 *)D_00572860[1] = v;

    t = *(s64 *)D_00572860[1];
    if (((t >> 0x1C) & 7) == 1) {
        *(s64 *)D_00572860[1] = (t & (s64)(s32)0x8FFFFFFF) | (s64)0x60000000;
    } else {
        *(s64 *)D_00572860[0] = (s64)0x60000000;
        *(s64 *)((char *)D_00572860[0] + 8) = 0;
        D_00572860[1] = 0;
        D_00572860[0] = (char *)D_00572860[0] + 16;
    }
    old = D_003FAA68;
    D_003FAA68 = D_00572860[0];
    dma_list_add(old, D_003FAB18, *(s32 *)((char *)D_003FAAFC + 0x10), 0, 1);
}
