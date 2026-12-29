/* FUN_0017e3e8: abre o pacote de desenho de um modelo: registradores do GS (mistura, teste), matriz e luzes.
 * Nomes sao hipoteses. */
#include "../include/common.h"

asm(".extern D_003F7D20, 4");
asm(".extern D_003F7D24, 1");

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Pkt {
    u8 *p;      /* 0x0 */
    u64 *tag;   /* 0x4 */
    u64 *gif;   /* 0x8 */
    u32 *vif;   /* 0xC */
} Pkt;

typedef struct Model {
    char p0[0x48];
    u16 f48;            /* 0x48 */
    char p4A[6];
    u64 alpha;          /* 0x50 */
    u8 fix;             /* 0x58 */
} Model;

extern s32 D_003F7D20;
extern s8 D_003F7D24;

extern void FUN_001736a8(Pkt *, V3 *);

static inline void pkt_ad(Pkt *k, u64 v, u64 r)
{
    ((u64 *)k->p)[0] = v;
    ((u64 *)k->p)[1] = r;
    k->p += 16;
}
#define AD(v, r) pkt_ad(k, v, r)

static inline void pkt_u32(Pkt *k, u32 x) { *(*(u32 **)&k->p)++ = x; }
static inline void pkt_f32(Pkt *k, f32 x) { *(*(f32 **)&k->p)++ = x; }
#define F(x) pkt_f32(k, x)

static inline void pkt_begin(Pkt *k)
{
    k->tag = (u64 *)k->p;
    k->p += 8;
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
    ((u64 *)k->p)[0] = ((u64)0x10000000 << 32 | 0x8000);
    ((u64 *)k->p)[1] = 0xE;
    k->gif = (u64 *)k->p;
    k->p += 16;
}
static inline void pkt_gifend(Pkt *k)
{
    *k->gif |= (((u64 *)k->p - k->gif) - 2) >> 1;
}
static inline void pkt_close(Pkt *k)
{
    *k->tag = ((((u64 *)k->p - k->tag) - 2) >> 1) | 0x10000000;
}
static inline u64 gs_alpha(s32 abcd, s32 fix) { return (u64)fix << 32 | abcd; }

static inline s32 has(Model *m, s32 f) { return (m->f48 & f) != 0; }

void FUN_0017e3e8(Pkt *k, f32 *m, V3 *pos, Model *mdl, s8 fade)
{
    V3 v;

    pkt_begin(k);
    pkt_u32(k, 0x11000000);
    pkt_alignC(k);
    pkt_u32(k, (has(mdl, 0x10) + 5) | 0x50000000);
    pkt_gif(k);
    AD(0, 0x3F);
    AD(0, 6);
    if (fade) {
        if (D_003F7D20 & 0x100)
            AD(gs_alpha(0x68, 0x80 - fade), 0x42);
        else
            AD(gs_alpha(0x64, 0x80 - fade), 0x42);
    } else {
        AD(mdl->alpha, 0x42);
    }
    if (mdl->f48 & 0x10)
        AD(gs_alpha(0x64, fade ? 0 : mdl->fix), 0x43);
    AD(0x507F5, 0x47);
    pkt_gifend(k);
    pkt_u32(k, 0x6C04C000);
    F(m[0]);
    F(m[1]);
    F(m[2]);
    F(m[3]);
    F(m[4]);
    F(m[5]);
    F(m[6]);
    F(m[7]);
    F(m[8]);
    F(m[9]);
    F(m[10]);
    F(m[11]);
    F(m[12]);
    F(m[13]);
    F(m[14]);
    F(m[15]);
    pkt_u32(k, D_003F7D24 | 0x04000000);
    pkt_u32(k, 0x14000002);
    v = *pos;
    FUN_001736a8(k, &v);
    pkt_align0(k);
    pkt_close(k);
}
