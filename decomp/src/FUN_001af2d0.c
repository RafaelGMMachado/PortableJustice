/* Define a area de texturas da memoria de video e monta o pacote fixo do estado de desenho (TEST, ALPHA,
   ...). Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Pkt {
    union { u8 *p; u32 *w; } c;  /* 0x0: cursor */
    u64 *tag;                    /* 0x4 */
    u64 *gif;                    /* 0x8 */
    u32 *direct;                 /* 0xC */
} Pkt;

asm(".extern D_003F8464, 4");
extern s32 D_003F8464, D_003FAA84, D_003FB10C;
extern u8 D_006B78F0[];
extern void FUN_001af110(void);

static inline void pkt_ad(Pkt *k, u64 v, u64 r)
{
    ((u64 *)k->c.p)[0] = v;
    ((u64 *)k->c.p)[1] = r;
    k->c.p += 16;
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
static inline void pkt_rgbaq(Pkt *k, u32 c, s32 q)
{
    ((u32 *)k->c.p)[0] = c;
    ((u32 *)k->c.p)[1] = q;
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

void texture_area_init(s32 base, s32 size)
{
    Pkt k;

    size = (size - (base & 0xFF)) >> 8;
    D_003FAA84 = (base + 0xFF) >> 8;
    D_003FB10C = size;
    FUN_001af110();
    D_003F8464 = D_003FB10C - 1;
    k.c.p = D_006B78F0;
    pkt_begin(&k);
    pkt_align(&k);
    pkt_direct(&k);
    pkt_gif(&k);
    pkt_ad(&k, 1, 0x14);
    pkt_ad(&k, 0x44, 0x42);
    pkt_ad(&k, 0x156, 0);
    pkt_ad(&k, 0x3001D, 0x47);
    pkt_rgbaq(&k, 0x80808080, 0);
    pkt_gifend(&k);
    pkt_directend(&k);
    pkt_close(&k);
    pkt_finish(&k);
}
