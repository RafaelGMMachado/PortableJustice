#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    /* 0x00 */ u8 *cur;
    /* 0x04 */ u8 *vif;
    /* 0x08 */ u8 *gif;
    /* 0x0C */ u8 *direct;
} Packet;

extern s32 FUN_0019c1a0(s32 x);
extern s32 FUN_0019c1c8(s32 y);
extern void *dma_list_add(void *list, s32 kind, void *tex, void *prev, s32 flag);
extern u8 *D_003FAA68;

static inline void addReg(Packet *p, u64 value, u64 reg)
{
    *(u64 *)p->cur = value;
    *(u64 *)(p->cur + 8) = reg;
    p->cur += 16;
}

void FUN_0033fbc0(Packet *p, void *tex, s32 scissor)
{
    s64 tag;

    if (scissor) {
        s32 w = FUN_0019c1a0(640) << 1;
        s32 h = FUN_0019c1c8(448) << 1;

        addReg(p, ((s64)w << 16) | ((s64)h << 48), 0x40);
    }
    *(s64 *)p->gif |= (s64)(((s64 *)p->cur - (s64 *)p->gif) - 2) >> 1;
    {
        u8 *q = p->cur - 4;

        *(u32 *)p->direct |= (q - p->direct) >> 4;
    }
    *(s64 *)p->vif = ((((s64 *)p->cur - (s64 *)p->vif) - 2) >> 1) | 0x10000000;
    tag = *(s64 *)p->vif;
    if (((tag >> 28) & 7) == 1) {
        *(s64 *)p->vif = (tag & (s32)0x8FFFFFFF) | 0x60000000;
    } else {
        *(s64 *)p->cur = 0x60000000;
        *(s64 *)(p->cur + 8) = 0;
        p->vif = 0;
        p->cur += 16;
    }
    if (tex) {
        void *list = D_003FAA68;

        D_003FAA68 = p->cur;
        dma_list_add(list, 5, tex, 0, 1);
    } else {
        void *list = D_003FAA68;

        D_003FAA68 = p->cur;
        dma_list_add(list, 5, 0, 0, 0);
    }
}
