/* FUN_0017da88: passadas extras de um objeto: abre um pacote GIF com o estado de mistura, desenha o objeto
 * uma vez por camada (cor + deslocamento) e restaura os registradores do GS. Nomes sao hipoteses. */
#include "../include/common.h"

typedef struct Pkt {
    u8 *p;      /* 0x0 */
    u64 *tag;   /* 0x4 */
    u64 *gif;   /* 0x8 */
    u32 *vif;   /* 0xC */
} Pkt;

typedef struct Obj {
    char p0[0x48];
    u16 f48;
    char p4A[6];
    u64 alpha;  /* 0x50 */
} Obj;

typedef struct Layer {
    u8 r, g, b, a;
    f32 scale;
} Layer;

#ifdef __mips__
extern void FUN_0017d720(Pkt *, Obj *, s32, s32);
#else
extern void FUN_0017d720(Pkt *, Obj *, long long, s32);
#endif

static inline void pkt_ad(Pkt *k, u64 v, u64 r)
{
    ((u64 *)k->p)[0] = v;
    ((u64 *)k->p)[1] = r;
    k->p += 16;
}

static inline void pkt_u32(Pkt *k, u32 x) { *(*(u32 **)&k->p)++ = x; }
static inline void pkt_f32(Pkt *k, f32 x) { *(*(f32 **)&k->p)++ = x; }
static inline void pkt_u8(Pkt *k, u8 x) { *k->p++ = x; }

static inline void pkt_begin(Pkt *k)
{
    k->tag = (u64 *)k->p;
    k->p += 8;
}

static inline void pkt_align(Pkt *k)
{
    u8 *q = k->p;
    while (((q - (u8 *)0) & 0xF) != 0xC)
        *q++ = 0;
    k->p = q;
}

static inline void pkt_align0(Pkt *k)
{
    u8 *q = k->p;
    while (((q - (u8 *)0) & 0xF) != 0)
        *q++ = 0;
    k->p = q;
}

static inline void pkt_gif(Pkt *k)
{
    k->vif = (u32 *)k->p;
    pkt_u32(k, 0x50000000);
    ((u64 *)k->p)[0] = ((u64)0x10000000 << 32 | 0x8000);
    ((u64 *)k->p)[1] = 0xE;
    k->gif = (u64 *)k->p;
    k->p += 16;
}

static inline void pkt_gif_end(Pkt *k)
{
    *k->gif |= (s64)(((u64 *)k->p - k->gif) - 2) >> 1;
    { u8 *e = k->p - 4; *k->vif |= (e - (u8 *)k->vif) >> 4; }
}

static inline void pkt_end(Pkt *k)
{
    *k->tag = ((((u64 *)k->p - k->tag) - 2) >> 1) | 0x10000000;
}

void FUN_0017da88(Pkt *k, Obj *obj, s8 add, Layer *l, s32 n)
{
    s32 i;

    if (obj->f48 & 0x20) {
        pkt_begin(k);
        pkt_align(k);
        pkt_gif(k);
        pkt_ad(k, 0, 0x1A);
        pkt_ad(k, 0x48, 0x1B);
        if (add)
            pkt_ad(k, 0x48, 0x42);
        else
            pkt_ad(k, 0x44, 0x42);
        pkt_ad(k, 0x71001, 0x47);
        pkt_gif_end(k);
        pkt_end(k);
        for (i = 0; i < n; i++) {
            pkt_begin(k);
            pkt_u32(k, 0x13000000);
            pkt_u32(k, 0x6002C000);
            pkt_u32(k, 1);
            pkt_f32(k, l[i].scale);
            pkt_u32(k, 0x6E01C002);
            pkt_u8(k, l[i].r);
            pkt_u8(k, l[i].g);
            pkt_u8(k, l[i].b);
            pkt_u8(k, l[i].a);
            pkt_u32(k, 0x1400002A);
            pkt_align0(k);
            pkt_end(k);
            FUN_0017d720(k, obj, -1, 0);
        }
        pkt_begin(k);
        pkt_u32(k, 0x13000000);
        pkt_u32(k, 0x6001C000);
        pkt_u32(k, 0);
        pkt_u32(k, 0x1400002A);
        pkt_align(k);
        pkt_gif(k);
        pkt_ad(k, 1, 0x1A);
        pkt_ad(k, obj->alpha, 0x42);
        pkt_ad(k, 0x507F5, 0x47);
        pkt_gif_end(k);
        pkt_align0(k);
        pkt_end(k);
    }
}
