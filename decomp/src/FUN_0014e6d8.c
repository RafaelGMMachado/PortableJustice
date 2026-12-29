#include "../include/function_names.h"
typedef int s32; typedef unsigned short u16;
typedef unsigned int u64t __attribute__((mode(DI)));

typedef struct { u64t *p; s32 pad4; u64t *tag; } Packet;

extern u16 *D_003FAB04;
extern s32 D_003FAB08;
extern s32 D_003FAB0C;
extern s32 D_003FAB1C;
extern s32 D_003F7318;
extern s32 D_003F7334;
extern char *D_003FAA64;
extern char *D_003FAA68;
extern Packet D_00572860;
extern void text_draw_glyphs(s32 x, s32 y, const u16 *str, s32 len);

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

static inline void dma_flush(void)
{
    s32 n = D_003FAB08 << 1;
    *D_003FAB04 += n;
    D_003FAB0C += D_003FAB08 << 1;
    D_003FAB08 = 0;
}

static inline void set_mode(u64t test, s32 mode)
{
    dma_flush();
    gif_open();
    gif_add(test, 0x22);
    gif_close();
    D_003FAB04 = (u16 *)D_00572860.p;
    D_00572860.p[0] = ((u64t)0x9000 << 46) | 0x8000;
    D_00572860.p[1] = 0x53;
    D_003FAB1C = mode;
    D_00572860.p += 2;
    D_003FAB0C += 3;
}

void text_draw(s32 x, s32 y, const u16 *str, s32 len)
{
    if (D_003F7318 - (s32)((D_003FAA68 - D_003FAA64) >> 3) < 6000)
        return;
    if (D_003F7334 == 0) {
        text_draw_glyphs(x, y, str, len);
        return;
    }
    set_mode(2, 2);
    text_draw_glyphs(x, y, str, len);
    set_mode(3, 3);
    text_draw_glyphs(x, y, str, len);
    set_mode(0, 0);
}
