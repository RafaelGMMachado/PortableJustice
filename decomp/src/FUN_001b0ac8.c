/* Desenha um retângulo liso (sprite) entre dois cantos da tela: monta o pacote GIF e o envia.
   Compilada com -O2 -G8, como as vizinhas do mesmo arquivo do jogo (exceção no function_flags.tsv).
   Métodos inline = classe de pacote do g++ (os mesmos da FUN_00177ac8). Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Pkt {
    union { u8 *p; u32 *w; } c;  /* 0x0: cursor */
    u64 *tag;                    /* 0x4 */
    u64 *gif;                    /* 0x8 */
} Pkt;

extern s32 D_003F7318;
extern s8 D_003F7374;
extern u8 *D_003FAA64;
extern u8 *D_003FAA68;

extern s32 screen_width(void);
extern s32 FUN_0031c488(void);
extern s32 dma_list_add(u8 *, s32, s32, s32, s32);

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
static inline void pkt_close(Pkt *k)
{
    *k->tag = ((((u64 *)k->c.p - k->tag) - 2) >> 1) | 0x10000000;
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
static inline void pkt_send(Pkt *k, s32 a, s32 b)
{
    u8 *old = D_003FAA68;
    D_003FAA68 = k->c.p;
    dma_list_add(old, a, b, 0, 0);
}
/* coordenada de tela para a do GS: centro em 0x8000, em 1/16 de pixel */
static inline s32 gs_coord(s32 p, s32 size)
{
    s32 t = p + 0x8000;

    return t - size;
}
static inline u64 gs_xyz(s32 x, s32 y, s32 z)
{
    return (u64)x | (u64)y << 16 | (u64)z << 32;
}

void rect_draw(s32 x, s32 y, s32 x2, s32 y2, s32 ctx, u32 color)
{
    Pkt k;

    if (D_003F7318 - ((D_003FAA68 - D_003FAA64) >> 3) < 0xBB8)
        return;
    k.c.p = D_003FAA68;
    pkt_begin(&k);
    pkt_u32(&k, 0x11000000);
    pkt_u32(&k, 0x50000007);
    pkt_gif(&k);
    pkt_rgbaq(&k, color, 0.0f);
    pkt_ad(&k, 0x44, 0x42);
    pkt_ad(&k, 0x46, 0);
    pkt_ad(&k, 0x31001, 0x47);
    if (D_003F7374 != 0) {
        x <<= 5;
        x = gs_coord(x, screen_width() << 4);
        y <<= 4;
        y = gs_coord(y, FUN_0031c488() << 3);
        x2 <<= 5;
        x2 = gs_coord(x2, screen_width() << 4);
        y2 <<= 4;
        y2 = gs_coord(y2, FUN_0031c488() << 3);
    } else {
        x <<= 4;
        x = gs_coord(x, screen_width() << 3);
        y <<= 4;
        y = gs_coord(y, FUN_0031c488() << 3);
        x2 <<= 4;
        x2 = gs_coord(x2, screen_width() << 3);
        y2 <<= 4;
        y2 = gs_coord(y2, FUN_0031c488() << 3);
    }
    pkt_ad(&k, gs_xyz(x, y, 10), 5);
    pkt_ad(&k, gs_xyz(x2, y2, 10), 5);
    pkt_gifend(&k);
    pkt_close(&k);
    pkt_finish(&k);
    pkt_send(&k, ctx, 0);
}
