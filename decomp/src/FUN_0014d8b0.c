#include "../include/function_names.h"
typedef int s32; typedef unsigned short u16;
typedef unsigned int u64t __attribute__((mode(DI)));

typedef struct { u64t *p; s32 pad4; u64t *tag; } Packet;

extern u16 *D_003FAB04;
extern s32 D_003FAB08;
extern s32 D_003FAB0C;
extern s32 D_003FAB14;
extern Packet D_00572860;
extern s32 screen_width(void);
extern s32 FUN_0031c488(void);

static inline void gif_add(u64t data, u64t reg)
{
    D_00572860.p[0] = data;
    D_00572860.p[1] = reg;
    D_00572860.p += 2;
}

static inline void gif_open(void)
{
    D_00572860.p[0] = (u64t)0x8000 << 45;
    D_00572860.p[1] = 0xE;
    D_00572860.tag = D_00572860.p;
    D_00572860.p += 2;
}

static inline void gif_close(void)
{
    D_00572860.tag[0] |= (s32)(D_00572860.p - D_00572860.tag - 2) >> 1;
}

void text_set_clip(s32 x, s32 y, s32 w, s32 h)
{

    x = x > -1 ? x : 0;
    y = y > -1 ? y : 0;
    { s32 n = D_003FAB08 << 1; *D_003FAB04 += n; }
    D_003FAB0C += D_003FAB08 << 1;
    D_003FAB08 = 0;
    if (screen_width() < w)
        w = screen_width();
    if (FUN_0031c488() - 1 < h)
        h = FUN_0031c488() - 1;
    gif_open();
    gif_add((x << 1) | ((u64t)((w << 1) - 1) << 16) | ((u64t)y << 32) | ((u64t)h << 48), 0x40);
    gif_close();
    D_003FAB04 = (u16 *)D_00572860.p;
    D_00572860.p[0] = ((u64t)0x9000 << 46) | 0x8000;
    D_00572860.p[1] = 0x53;
    D_003FAB14 = 1;
    D_00572860.p += 2;
    D_003FAB0C += 3;
}
