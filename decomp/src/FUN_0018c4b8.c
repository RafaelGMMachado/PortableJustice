/* FUN_0018c4b8: desenha as partículas dos 4 grupos de D_005ECD20 (pacote DMA/VIF/GIF próprio; para
 * cada partícula viva, projeta e emite um leque que copia o framebuffer). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat4 { f32 m[16]; } Mat4;

typedef struct Pkt {
    u8 *p;      /* 0x0 */
    u64 *tag;   /* 0x4 */
    u64 *gif;   /* 0x8 */
    u32 *vif;   /* 0xC */
} Pkt;

typedef struct Block { struct Block *next; } Block;

typedef struct Particle {
    s16 x, y, z;    /* 0x00 */
    u16 time;       /* 0x06 */
    u16 vx, vy, vz; /* 0x08 */
    u16 unkE;       /* 0x0E */
} Particle;

typedef struct Group {
    Block *head;    /* 0x00 */
    Block *tail;    /* 0x04 */
    s32 first;      /* 0x08 */
    s32 used;       /* 0x0C */
} Group;

typedef struct Kind {
    u8 pad0[0xC];
    f32 grow;       /* 0x0C */
    u8 pad10[0xC];
    f32 size;       /* 0x1C */
    f32 spin;       /* 0x20 */
    u8 pad24[8];
    f32 alpha;      /* 0x2C */
    u8 pad30[0xC];
    f32 fade;       /* 0x3C */
} Kind;

typedef struct Ofs { s32 u, v; } Ofs;

extern u8 *D_003FAA68;
extern u8 *D_003FAA64;
extern s32 D_003FAA6C;
extern s32 D_003F7318;
extern u16 D_003FAFA8;
extern s32 D_005EDC70[];
extern Group D_005ECD20[];
extern Block D_00616AF8[];
extern Particle D_00616C00[][256];
extern Kind D_00656C80[];
extern Ofs D_006168F8[];
extern Mat4 D_006BC830;

extern s32 FUN_00177090(s32 *);
extern f32 matrix_transform_point_w(V3 *, Mat4 *, V3 *);
extern s32 dma_list_add(u8 *, s32, s32, s32, s32);

static inline void pkt_ad(Pkt *k, u64 v, u64 r)
{
    ((u64 *)k->p)[0] = v;
    ((u64 *)k->p)[1] = r;
    k->p += 16;
}
static inline void pkt_u32(Pkt *k, u32 x)
{
    *(*(u32 **)&k->p)++ = x;
}
static inline void pkt_rgbaq(Pkt *k, u32 c, f32 q)
{
    *(u32 *)k->p = c;
    ((f32 *)k->p)[1] = q;
    ((u64 *)k->p)[1] = 1;
    k->p += 16;
}
static inline void pkt_alignC(Pkt *k)
{
    u8 *q = k->p;
    while (((__PTRDIFF_TYPE__)q & 0xF) != 0xC)
        *q++ = 0;
    k->p = q;
}
static inline void pkt_align0(Pkt *k)
{
    u8 *q = k->p;
    while (((__PTRDIFF_TYPE__)q & 0xF) != 0)
        *q++ = 0;
    k->p = q;
}
static inline void pkt_begin(Pkt *k)
{
    k->tag = (u64 *)k->p;
    k->p += 8;
}
static inline void pkt_vif(Pkt *k)
{
    k->vif = (u32 *)k->p;
    pkt_u32(k, 0x50000000);
}
static inline void pkt_gif(Pkt *k, u64 tag)
{
    ((u64 *)k->p)[0] = tag;
    ((u64 *)k->p)[1] = 0xE;
    k->gif = (u64 *)k->p;
    k->p += 16;
}
static inline void pkt_gifend(Pkt *k)
{
    *k->gif |= (((u64 *)k->p - k->gif) - 2) >> 1;
}
static inline void pkt_vifend(Pkt *k)
{
    u8 *e = k->p - 4;
    *k->vif |= (e - (u8 *)k->vif) >> 4;
}
static inline void pkt_close(Pkt *k)
{
    *k->tag = ((((u64 *)k->p - k->tag) - 2) >> 1) | 0x10000000;
}
static inline void pkt_ret(Pkt *k)
{
    if ((((s64)*k->tag >> 28) & 7) == 1) {
        *k->tag = (*k->tag & ~0x70000000) | 0x60000000;
    } else {
        ((u64 *)k->p)[0] = 0x60000000;
        ((u64 *)k->p)[1] = 0;
        k->tag = 0;
        k->p += 16;
    }
}
static inline s32 room(u8 *p)
{
    return D_003F7318 - ((p - D_003FAA64) >> 3);
}


static inline u64 bitbltbuf(s32 sbp, s32 sbw, s32 spsm, s32 dbp, s32 dbw, s32 dpsm)
{
    return sbp | (sbw << 16) | (spsm << 24) | ((u64)dbp << 32) | ((u64)dbw << 48) | ((u64)dpsm << 56);
}
static inline u64 trxpos(s32 sx, s32 sy, s32 dx, s32 dy, s32 dir)
{
    return (u64)sx | ((u64)sy << 16) | ((u64)dx << 32) | ((u64)dy << 48) | ((u64)dir << 59);
}
static inline u64 trxreg(s32 w, s32 h) { return (u64)w | ((u64)h << 32); }
static inline u64 uv(s32 u, s32 v) { return u | v << 16; }
static inline u32 rgba8(u8 r, u8 g, u8 b, u8 a) { return r | g << 8 | b << 16 | a << 24; }
static inline u64 xyz(s32 x, s32 y, s32 z) { return (s64)x | (s64)y << 16 | (s64)z << 32; }

/* Pixels do GS na largura para cada um na altura; o port troca numa imagem mais larga que 4:3 (port/app/ripples.c). */
#ifndef WAVES_DITHER
#define WAVES_DITHER 0x1212303012123030ULL
#endif
#ifndef WAVE_SHOWN
#define WAVE_SHOWN(x, y, size)
#endif
#ifndef ACROSS
#define ACROSS(x, n) ((x) * (n))
#endif

void particles_draw_refraction(void)
{
    Pkt pkt;
    V3 v;
    s32 tex;
    s32 budget;
    s32 i;

    tex = FUN_00177090(D_005EDC70);

    for (i = 0; i < 4; i++) {
        Group *g = &D_005ECD20[i];
        if (g->head != 0)
            break;
    }
    if (i == 4)
        return;
    if (room(D_003FAA68) < 0xBB8)
        return;

    pkt.p = D_003FAA68;
    pkt_begin(&pkt);
    pkt_u32(&pkt, 0x11000000);
    pkt_alignC(&pkt);
    pkt_vif(&pkt);
    budget = 0x64;
    pkt_gif(&pkt, ((u64)0x8476 << 45) | 0x8000);
    pkt_ad(&pkt, 0, 0x3F);
    pkt_ad(&pkt, 0, 6);
    pkt_ad(&pkt, bitbltbuf(D_003FAA6C >> 13, 20, 2, 0, 2, 2), 0x50);
    pkt_ad(&pkt, 0x61, 0x14);
    pkt_ad(&pkt, 0x71001, 0x47);
    pkt_ad(&pkt, WAVES_DITHER, 0x44);
    pkt_ad(&pkt, 0x44, 0x42);
    pkt_gifend(&pkt);

    for (i = 0; i < 4; i++) {
        Group *g = &D_005ECD20[i];
        Block *head = g->head;

        if (head != 0) {
            Block *b = head;
            Block *tail = g->tail;
            s32 first = g->first;
            s32 used = g->used;
            s32 end;
            Particle *blk;

            while (1) {
                s32 n;
                s32 isHead;

                isHead = b == head;
                n = 1;
                end = b == tail ? used : 0x100;
                blk = D_00616C00[b - D_00616AF8];
                if (isHead)
                    n = first;

                while (n < end && budget-- >= 0) {
                    Particle *q = &blk[n];
                    Kind *k;
                    f32 age = (s16)D_003FAFA8 - (s16)q->time;
                    f32 dt = age * (1.0f / 4096.0f);
                    f32 w;
                    f32 rw;
                    s32 alpha;

                    n++;
                    k = &D_00656C80[(s16)q->unkE >> 2];
                    v.x = q->x + (s16)q->vx * dt;
                    v.y = q->y + (s16)q->vy * dt;
                    v.z = q->z + (s16)q->vz * dt;
                    if ((n & 0x1F) == 0x1F)
                        n += 2;

                    w = matrix_transform_point_w(&v, &D_006BC830, &v);
                    if (w < 20.0f)
                        continue;
                    if (__builtin_fabsf(v.x) > w * 700.0f)
                        continue;
                    if (__builtin_fabsf(v.y) > w * 300.0f)
                        continue;

                    rw = 1.0f / w;
                    alpha = k->alpha + k->fade * age;
                    v.x *= rw;
                    v.y *= rw;
                    v.z *= rw;
                    if (alpha > 0 WAVE_SHOWN(v.x, v.y, (k->size + k->grow * age) * rw)) {
                        s32 size;
                        s32 sx, sy, sz;
                        s32 rot;
                        s32 x0, y0, x1, y1;
                        s32 su, sv;
                        s32 h;
                        s32 h2, w4;
                        s32 maxU, maxV;
                        s32 umax, vmax;

                        pkt_gif(&pkt, ((u64)0x8576 << 45) | 0x8000);

                        size = (k->size + k->grow * age) * 16.0f * rw;
                        sy = (s32)(v.y * 16.0f) + 0x8000;
                        sx = (s32)(v.x * 16.0f) + 0x8000;
                        sz = v.z * 16.0f;
                        rot = (f32)((s16)D_003FAFA8 + n * 0x66) * k->spin;
                        rot &= 0x3F;
                        if (size < 0)
                            size = 0;
                        if (size > 0x1F0)
                            size = 0x1F0;

                        x0 = sx - ACROSS(size, 2);
                        y0 = sy - size;
                        x1 = sx + ACROSS(size, 2);
                        y1 = sy + size;

                        su = ((x0 - 0x8000) >> 4) + 0x280;
                        sv = ((y0 - 0x8000) >> 4) + 0xE0;
                        su += D_006168F8[rot].u;
                        sv += D_006168F8[rot].v;
                        h = (size + 0xF) >> 4;
                        h2 = h * 2;
                        w4 = ACROSS(h, 4);

                        maxU = 0x4FE - ACROSS(h, 4);
                        maxV = 0x1BE - h * 2;
                        if (su < 0)
                            su = 0;
                        if (sv < 0)
                            sv = 0;
                        if (su > maxU)
                            su = maxU;
                        if (sv > maxV)
                            sv = maxV;
                        pkt_ad(&pkt, trxpos(su, sv, 0, 0, 0), 0x51);
                        pkt_ad(&pkt, trxreg(w4, h2), 0x52);
                        pkt_ad(&pkt, 2, 0x53);
                        pkt_ad(&pkt, 0, 0x3F);

                        umax = (ACROSS(h, 4) - 1) << 4;
                        vmax = (h * 2 - 1) << 4;
                        pkt_ad(&pkt, uv((0x10 + umax) >> 1, (0x10 + vmax) >> 1), 3);
                        pkt_rgbaq(&pkt, rgba8(0x80, 0x80, 0x80, alpha < 0x81 ? alpha : 0x80), 0.0f);
                        pkt_ad(&pkt, xyz((x0 + x1) >> 1, (y0 + y1) >> 1, sz), 0xD);
                        pkt_rgbaq(&pkt, 0x808080, 0.0f);
                        pkt_ad(&pkt, uv(0x10, 0x10), 3);
                        pkt_ad(&pkt, xyz(x0, y0, sz), 0xD);
                        pkt_ad(&pkt, uv(umax, 0x10), 3);
                        pkt_ad(&pkt, xyz(x1, y0, sz), 5);
                        pkt_ad(&pkt, uv(umax, vmax), 3);
                        pkt_ad(&pkt, xyz(x1, y1, sz), 5);
                        pkt_ad(&pkt, uv(0x10, vmax), 3);
                        pkt_ad(&pkt, xyz(x0, y1, sz), 5);
                        pkt_ad(&pkt, uv(0x10, 0x10), 3);
                        pkt_ad(&pkt, xyz(x0, y0, sz), 5);
                        pkt_gifend(&pkt);
                    }
                }

                if (b == tail)
                    break;
                b = b->next;
            }
        }
    }

    pkt_gif(&pkt, ((u64)0x8476 << 45) | 0x8000);
    pkt_ad(&pkt, 0x3131757531317575ULL, 0x44);
    pkt_gifend(&pkt);
    pkt_vifend(&pkt);
    pkt_align0(&pkt);
    pkt_close(&pkt);
    pkt_ret(&pkt);
    {
        u8 *old = D_003FAA68;
        D_003FAA68 = pkt.p;
        dma_list_add(old, 2, tex, 0, 0x44);
    }
}
