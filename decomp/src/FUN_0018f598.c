#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_float.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Trail {          /* 0x410 bytes */
    u64 pts[0x80];              /* 0x000 */
    s16 id;                     /* 0x400 */
    s16 age;                    /* 0x402 */
    u8 start;                   /* 0x404 */
    u8 end;                     /* 0x405 */
    s8 tex;                     /* 0x406 */
    u8 flags;                   /* 0x407 */
    s16 width;                  /* 0x408 */
    u8 r, g, b, a;              /* 0x40A */
    u8 p40E;
    u8 size;                    /* 0x40F */
} Trail;

typedef struct Ent {            /* 0x734 bytes */
    char p0[0x700];
    V3 pos;                     /* 0x700 */
    V3 dir;                     /* 0x70C */
    f32 f718;                   /* 0x718 */
    f32 f71C;                   /* 0x71C */
    Trail *s0;                  /* 0x720 */
    Trail *s1;                  /* 0x724 */
    s32 t;                      /* 0x728 */
    s8 used;                    /* 0x72C */
    s8 lvl;                     /* 0x72D */
    u8 p72E[2];
    s32 id;                     /* 0x730 */
} Ent;

typedef struct Tex { s32 name; s32 data; s32 size; } Tex;

typedef struct Pkt {
    u8 *p;      /* 0x0 */
    u64 *tag;   /* 0x4 */
    u64 *gif;   /* 0x8 */
    u32 *vif;   /* 0xC */
} Pkt;

extern Ent D_006048D8[];
extern Trail D_00657480[];
extern struct { s32 n; } D_003FAFB0;
extern struct { u32 seed; } D_003F7278;
extern struct { s32 n; } D_003F736C;
extern u8 *D_003FAA68;
extern f32 D_003A59F0[];
extern char D_003F7EB0[];
extern char D_003D1F20[];
extern char D_005EDC80[];

extern void FUN_0018eaf8(Ent *);
extern s32 game_is_paused(void);
extern void FUN_0018e900(Ent *, f32, s32);
extern void FUN_0018e6b0(Ent *, BYREF(V3), BYREF(V3), s32, f32);
extern void *lump_get(char *);
extern Tex *lump_find_entry(void *, char *, s32);
extern s32 FUN_00177090(void *);
extern s32 dma_list_add(u8 *, s32, s32, s32, s32);

static inline void pkt_ad(Pkt *k, u64 v, u64 r)
{
    ((u64 *)k->p)[0] = v;
    ((u64 *)k->p)[1] = r;
    k->p += 16;
}
#define AD(v, r) pkt_ad(&pkt, v, r)

static inline void trail_clear(Trail *t) { t->end = 0; t->start = 0; }
static inline void pkt_u32(Pkt *k, u32 x) { *(*(u32 **)&k->p)++ = x; }
static inline void pkt_f32(Pkt *k, f32 x) { *(*(f32 **)&k->p)++ = x; }

static inline void pkt_begin(Pkt *k)
{
    k->tag = (u64 *)k->p;
    k->p += 8;
}
static inline void pkt_dma(Pkt *k, u64 c)
{
    k->tag = (u64 *)k->p;
    pkt_ad(k, 0x10000000, c);
}
static inline void pkt_ref(Pkt *k, u64 a, s32 n)
{
    { u64 w = 0x30000000; w |= n; *(u64 *)k->p = a << 32 | w; }
    pkt_begin(k);
}
static inline void pkt_alignC(Pkt *k)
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
static inline void pkt_gifend(Pkt *k)
{
    *k->gif |= (((u64 *)k->p - k->gif) - 2) >> 1;
    { u8 *e = k->p - 4; *k->vif |= (e - (u8 *)k->vif) >> 4; }
}
static inline void pkt_close(Pkt *k)
{
    *k->tag = ((((u64 *)k->p - k->tag) - 2) >> 1) | 0x10000000;
}
static inline u32 vif_unpack(u32 addr, u32 num, u32 vn, u32 vl)
{
    return (((addr | num << 16) | vl << 24) | vn << 26) | 0x60000000;
}

void trails_draw_all(void)
{
    s32 i;

    for (i = 0; i < 40; i++) {
        Ent *e = &D_006048D8[i];

        if (e->used) {
            if (e->t < D_003F736C.n) {
                FUN_0018eaf8(e);
            } else {
                u32 seed;
                V3 p0;
                V3 p1;

                D_003FAFB0.n = 0;
                if (!game_is_paused())
                    FUN_0018e900(e, e->f718, e->lvl);
                D_003FAFB0.n = 0;
                trail_clear(e->s0);
                trail_clear(e->s1);
                e->s0->age = 0;
                e->s1->age = 0;
                p0 = e->pos;
                p1 = e->dir;
                seed = D_003F7278.seed;
                D_003F7278.seed = D_003F736C.n * 0x229 + i * 0x3F3;
                FUN_0018e6b0(e, BYREF_ARG(p0), BYREF_ARG(p1), e->lvl, 1.0f);
                D_003F7278.seed = seed;
            }
        }
    }

    {
        Pkt pkt;
        Tex *tex;
        s32 len;
        s32 mpg;
        s32 vtx;
        s32 j;

        pkt.p = D_003FAA68;
        pkt_begin(&pkt);
        pkt_u32(&pkt, 0x11000000);
        pkt_alignC(&pkt);
        pkt_gif(&pkt);
        AD(0, 0x3F);
        AD(0, 6);
        AD(0x61, 0x14);
        AD((u64)0x800 << 32 | 0x20000A, 8);
        AD(0x71001, 0x47);
        AD(0, 0x45);
        pkt_gifend(&pkt);
        pkt_align0(&pkt);
        pkt_close(&pkt);

        tex = lump_find_entry(lump_get(D_003F7EB0), D_003D1F20, 1);
        len = (tex->size + 0xF) >> 4;
        pkt_ref(&pkt, tex->data, len);
        len *= 16;
        mpg = (0x4000 - len) >> 3;
        pkt_u32(&pkt, 0);
        pkt_u32(&pkt, mpg | len << 13 | 0x4A000000);

        vtx = 0;
        for (j = 0; j < 64; j++) {
            Trail *t = &D_00657480[j];

            if (t->id != 0 && t->start != t->end) {
                s32 s;
                s32 n;

                pkt_begin(&pkt);
                pkt_u32(&pkt, 0);
                pkt_u32(&pkt, 0);
                pkt_u32(&pkt, 0);
                pkt_u32(&pkt, 0x6C060000);
                if (t->flags & 2) {
                    pkt_u32(&pkt, 0x801E);
                    pkt_u32(&pkt, 0x50AE4000);
                    pkt_u32(&pkt, 0x43431);
                    pkt_u32(&pkt, 0);
                } else {
                    pkt_u32(&pkt, 0x801E);
                    pkt_u32(&pkt, 0x40AA4000);
                    pkt_u32(&pkt, 0x4343);
                    pkt_u32(&pkt, 0);
                }
                pkt_u32(&pkt, 1);
                pkt_u32(&pkt, 0x20000000);
                pkt_u32(&pkt, 0xE1);
                pkt_u32(&pkt, 0);
                pkt.p -= 4;
                pkt_f32(&pkt, D_003A59F0[t->tex + 1] - D_003A59F0[t->tex] - 1.0f);
                pkt_u32(&pkt, t->r);
                pkt_u32(&pkt, t->g);
                pkt_u32(&pkt, t->b);
                pkt_u32(&pkt, (s32)((f32)t->a * 0.35f));
                if (t->flags & 8) AD(9, 0x42); else if (t->flags & 4) AD(0x48, 0x42); else AD(0x44, 0x42);
                pkt_f32(&pkt, 524288.0f);
                pkt_f32(&pkt, D_003A59F0[t->tex] + 524288.5f);
                pkt_f32(&pkt, EE_DIV(128.0f, (f32)t->width));
                pkt_f32(&pkt, (f32)(t->size * 40));
                pkt_u32(&pkt, 0);
                pkt_u32(&pkt, 0);
                pkt_u32(&pkt, (t->start & 1) + 1);
                pkt_f32(&pkt, (f32)t->age);
                pkt_u32(&pkt, 0x14000028);
                pkt_align0(&pkt);
                pkt_close(&pkt);

                s = t->start & 0xFE;
                n = (t->end - s) & 0x7F;
                while (n > 0) {
                    s32 c = n < 0x21 ? n : 0x20;
                    s32 q;

                    if (0x80 - s < c)
                        c = 0x80 - s;
                    q = (c + 1) & ~1;
                    pkt_ref(&pkt, (u32)(s * 8 + (u32)(__SIZE_TYPE__)t), (q * 8) >> 4);
                    { s32 top = vtx + 0x80; top -= c;
                    pkt_u32(&pkt, top | 0x04000000);
                    pkt_u32(&pkt, vif_unpack(top, q, 3, 1)); }
                    vtx ^= 0x200;
                    if (t->flags & 2)
                        pkt_dma(&pkt, mpg | 0x14000000);
                    else
                        pkt_dma(&pkt, 0x14000026);
                    n -= c;
                    s = (s + c) & 0x7F;
                }
            }
        }

        pkt_begin(&pkt);
        pkt_u32(&pkt, 0x10000000);
        pkt_alignC(&pkt);
        pkt_gif(&pkt);
        AD(0, 8);
        AD(1, 0x45);
        pkt_gifend(&pkt);
        pkt_align0(&pkt);
        pkt_close(&pkt);

        {
            s64 tg = *pkt.tag;
            if (((tg >> 28) & 7) == 1) {
                *pkt.tag = (tg & ~0x70000000) | 0x60000000;
            } else {
                AD(0x60000000, 0);
                pkt.tag = 0;
            }
        }
        {
            u8 *old = D_003FAA68;
            D_003FAA68 = pkt.p;
            dma_list_add(old, 4, FUN_00177090(D_005EDC80), 0, 0);
        }
    }
}
