/* Sprite com recorte (SCISSOR) e espelhamento opcional.
   Compilada com -O2 -G8, como a FUN_001b0ac8 (falta a linha no function_flags.tsv). Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Pkt {
    union { u8 *p; u32 *w; } c;  /* 0x0: cursor */
    u64 *tag;                    /* 0x4 */
    u64 *gif;                    /* 0x8 */
    u32 *direct;                 /* 0xC */
} Pkt;

typedef struct {
    s16 w;
    s16 h;
} Img;

extern s32 D_003F7318;
extern u8 *D_003FAA64;
extern u8 *D_003FAA68;
extern u8 D_006B78F0[];
extern s32 D_003F7334;
extern s8 D_003F7374;
extern s32 D_003F72BC;
extern s32 D_003F72C0;

extern s32 FUN_00147e10(void);

extern s32 screen_width(void);
extern s32 FUN_0031c488(void);
extern void sprite_append(Pkt *, Img *, s32, s32, s32, s32, s32, s32);
extern s32 dma_list_add(u8 *, s32, Img *, s32, s32);

static inline void pkt_ad(Pkt *k, u64 v, u64 r)
{
    ((u64 *)k->c.p)[0] = v;
    ((u64 *)k->c.p)[1] = r;
    k->c.p += 16;
}
static inline void pkt_u32(Pkt *k, u32 x)
{
    *k->c.w++ = x;
}
static inline void pkt_begin(Pkt *k)
{
    k->tag = (u64 *)k->c.p;
    k->c.p += 8;
}
static inline void pkt_direct(Pkt *k)
{
    k->direct = k->c.w;
    *k->c.w++ = 0x50000000;
}
static inline void pkt_gif(Pkt *k)
{
    ((u64 *)k->c.p)[0] = ((u64)0x10000000 << 32 | 0x8000);
    ((u64 *)k->c.p)[1] = 0xE;
    k->gif = (u64 *)k->c.p;
    k->c.p += 16;
}
static inline void pkt_rgbaq(Pkt *k, u32 c, f32 q)
{
    *(u32 *)k->c.p = c;
    ((f32 *)k->c.p)[1] = q;
    ((u64 *)k->c.p)[1] = 1;
    k->c.p += 16;
}
static inline void pkt_gifend(Pkt *k)
{
    *k->gif |= (((u64 *)k->c.p - k->gif) - 2) >> 1;
}
static inline void pkt_directend(Pkt *k)
{
    u8 *end = k->c.p - 4;

    *k->direct |= (end - (u8 *)k->direct) >> 4;
}
static inline void pkt_close(Pkt *k)
{
    *k->tag = ((((u64 *)k->c.p - k->tag) - 2) >> 1) | 0x10000000;
}
static inline void pkt_align(Pkt *k)
{
    u8 *p = k->c.p;

    while (((__SIZE_TYPE__)p & 0xF) != 0xC) {
        *p++ = 0;
    }
    k->c.p = p;
}
static inline void pkt_finish(Pkt *k)
{
    s64 t = *k->tag;

    if (((t >> 28) & 7) == 1) {
        *k->tag = (t & ~0x70000000) | 0x60000000;
    } else {
        pkt_ad(k, 0x60000000, 0);
        k->tag = 0;
    }
}
static inline u64 gs_scissor(s32 x0, s32 x1, s32 y0, s32 y1)
{
    return (u64)x0 | (u64)x1 << 16 | (u64)y0 << 32 | (u64)y1 << 48;
}
static inline void pkt_send(Pkt *k, s32 a, Img *b)
{
    u8 *old = D_003FAA68;

    D_003FAA68 = k->c.p;
    dma_list_add(old, a, b, 0, 1);
}

void sprite_draw_clipped(Img *img, s32 x, s32 y, s32 ctx, u32 color, s32 x0, s32 y0, s32 x1, s32 y1, s8 flipu, s8 flipv)
{
    Pkt k;
    s32 u0;
    s32 v0;
    s32 u1;
    s32 v1;
    s32 sy0;
    s32 sy1;
    s32 sw;

    if (D_003F7318 - ((D_003FAA68 - D_003FAA64) >> 3) < 0xBB8)
        return;
    k.c.p = D_003FAA68;
    pkt_begin(&k);
    pkt_u32(&k, 0x11000000);
    pkt_direct(&k);
    pkt_gif(&k);
    pkt_ad(&k, 0, 0x3F);
    pkt_ad(&k, 0, 6);
    pkt_gifend(&k);
    pkt_directend(&k);
    pkt_close(&k);
    pkt_ad(&k, (u64)(s32)(__SIZE_TYPE__)D_006B78F0 << 32 | 0x50000000, 0);
    pkt_begin(&k);
    pkt_align(&k);
    pkt_direct(&k);
    pkt_gif(&k);
    if (color != 0x80808080) {
        pkt_rgbaq(&k, color, 0.0f);
    }
    if (x0 < 0) {
        x0 = 0;
    }
    if (y0 < 0) {
        y0 = 0;
    }
    if (screen_width() < x1) {
        x1 = screen_width();
    }
    if (FUN_0031c488() - 1 < y1) {
        y1 = FUN_0031c488() - 1;
    }
    if (D_003F7374 != 0) {
        s32 h;

        if (D_003F7334 != 0) {
            h = ((y1 >> 1) + (y1 & 1)) * 2 - 1;
        } else {
            h = ((y1 >> 1) + (FUN_00147e10() & 1) * (y1 & 1)) * 2 - 1;
        }
        pkt_ad(&k, gs_scissor(x0 * 2, x1 * 2 - 1, y0, h), 0x40);
    } else {
        pkt_ad(&k, gs_scissor(x0, x1, y0, y1), 0x40);
    }
    u0 = 0;
    v0 = 0;
    u1 = img->w;
    v1 = img->h;
    if (flipu) {
        u0 = u1;
        u1 = 0;
    }
    if (flipv) {
        v0 = v1;
        v1 = 0;
    }
    sprite_append(&k, img, x, y, u0, v0, u1, v1);
    sy0 = D_003F72BC * FUN_0031c488() / 224;
    sw = screen_width();
    sy1 = D_003F72C0 * FUN_0031c488() / 224;
    pkt_ad(&k, gs_scissor(0, sw * 2 - 1, sy0, sy1), 0x40);
    pkt_gifend(&k);
    pkt_directend(&k);
    pkt_close(&k);
    pkt_finish(&k);
    pkt_send(&k, ctx, img);
}
