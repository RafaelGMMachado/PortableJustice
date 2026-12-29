/* Sprite texturizado na tela: monta o pacote DMA/VIF/GIF e o envia.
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
static inline void pkt_gifend2(Pkt *k)
{
    *k->gif |= (s64)((u64 *)k->c.p - k->gif - 2) >> 1;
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
static inline void pkt_send(Pkt *k, s32 a, Img *b)
{
    u8 *old = D_003FAA68;

    D_003FAA68 = k->c.p;
    dma_list_add(old, a, b, 0, 1);
}

void sprite_draw(Img *img, s32 x, s32 y, s32 ctx, u32 color)
{
    Pkt k;

    if (D_003F7318 - ((D_003FAA68 - D_003FAA64) >> 3) < 0xBB8)
        return;
    if (screen_width() < x)
        return;
    if (FUN_0031c488() < y)
        return;
    if (x + img->w < 0)
        return;
    if (y + img->h < 0)
        return;
    y++;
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
    sprite_append(&k, img, x, y, 0, 0, img->w, img->h);
    pkt_gifend2(&k);
    pkt_directend(&k);
    pkt_close(&k);
    pkt_finish(&k);
    pkt_send(&k, ctx, img);
}
