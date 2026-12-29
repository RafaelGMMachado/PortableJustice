/* FUN_0018cfc0: desenha os sprites de D_005EDD00, um pacote DMA/GIF por textura, e o entrega à
 * FUN_0011a3e0. Métodos inline = classe de pacote do g++ (os mesmos da FUN_00190418).
 * No original, sprite com flags & 8 sem rotação (& 1) usa ix/iy (zerados), não fx/fy.
 * Só para casar: o `case 0: mode = 3`, `regs` nos dois ramos do giftag e o asm vazio antes dos AD. */
#include "../include/function_names.h"
asm(".extern D_003F7E94, 4");
#include "../include/common.h"
#include "../include/ee_float.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat4 { f32 m[16]; } Mat4;
typedef struct Mat34 { f32 m[12]; } Mat34;

typedef struct Pkt {
    u8 *p;      /* 0x0 */
    u64 *tag;   /* 0x4 */
    u64 *gif;   /* 0x8 */
    u32 *vif;   /* 0xC */
} Pkt;

typedef struct Tex { s16 w; s16 h; } Tex;

typedef struct Spr {
    V3 pos;         /* 0x00 */
    f32 size;       /* 0x0C */
    f32 depth;      /* 0x10 */
    u8 r, g, b, a;  /* 0x14 */
    Tex *tex;       /* 0x18 */
    s16 angle;      /* 0x1C */
    u16 flags;      /* 0x1E */
} Spr;

extern u8 *D_003FAA68;
extern u8 *D_003FAA64;
extern s32 D_003F7318;
extern s32 D_003F7E94;
extern Spr D_005EDD00[];
extern Mat34 D_006BC800;
extern Mat4 D_006BC830;

extern s32 screen_width(void);
extern s32 FUN_0031c488(void);
extern f32 matrix_transform_point_w(V3 *, Mat4 *, V3 *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern s32 dma_list_add(u8 *, s32, Tex *, s32, s32);

static inline void pkt_ad(Pkt *k, u64 v, u64 r)
{
    ((u64 *)k->p)[0] = v;
    ((u64 *)k->p)[1] = r;
    k->p += 16;
}
#define AD(v, r) pkt_ad(&pkt, v, r)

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
static inline void pkt_gif(Pkt *k)
{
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
/* o último tag CNT vira RET; se não for CNT, acrescenta um RET vazio */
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

static inline const s32 *imax(const s32 *a, const s32 *b) { return *a < *b ? b : a; }
static inline const s32 *imin(const s32 *a, const s32 *b) { return *b < *a ? b : a; }
static inline s32 clamp(const s32 *x)
{
    const s32 hi = 7;
    const s32 lo = 0;
    return *imin(imax(x, &lo), &hi);
}

static inline void v3_set(V3 *o, f32 x, f32 y, f32 z) { o->x = x; o->y = y; o->z = z; }
static inline void v3_mul(V3 *o, const V3 *a, f32 s) { v3_set(o, a->x * s, a->y * s, a->z * s); }
static inline void v3_sub(V3 *o, const V3 *a, const V3 *b) { v3_set(o, a->x - b->x, a->y - b->y, a->z - b->z); }

static inline u32 rgba8(u8 r, u8 g, u8 b, u8 a) { return r | g << 8 | b << 16 | a << 24; }
static inline u64 xyz(s32 x, s32 y, s32 z) { return (s64)x | (s64)y << 16 | (s64)z << 32; }
static inline s32 gs(f32 x, f32 k) { return (s32)(x * k + 32768.0f); }

/* Pixels do GS na largura para cada um na altura; o port troca numa imagem mais larga que 4:3 (port/app/sprites.c). */
#ifndef ACROSS
#define ACROSS(x, n) ((x) * (n))
#endif

void face_sprites_draw(s32 kind)
{
    Pkt pkt;
    V3 v;
    V3 tmp;
    V3 off;
    V3 axis;
    s32 mode;
    s32 sel;
    s32 i;
    Tex *tex;

    if (D_003F7E94 == 0)
        return;

    mode = 3;
    switch (kind) {
    case 0:
        mode = 3;
        break;
    case 1:
        mode = 4;
        break;
    case 2:
        mode = 7;
        kind = 0;
        break;
    }
    mode = clamp(&mode);

    if (room(D_003FAA68) >= 0x1770) {
        for (;;) {
            sel = 0;
            tex = 0;
            for (i = 0; i < D_003F7E94; i++) {
                if (D_005EDD00[i].tex && kind == ((D_005EDD00[i].flags >> 2) & 1)) {
                    tex = D_005EDD00[i].tex;
                    sel = (s16)D_005EDD00[i].flags;
                    break;
                }
            }
            if (i == D_003F7E94)
                break;

            pkt.p = D_003FAA68;
            pkt_begin(&pkt);
            pkt_u32(&pkt, 0x11000000);
            pkt_alignC(&pkt);
            pkt_vif(&pkt);
            {
                u64 *g = (u64 *)pkt.p;
                u64 regs;
                if (D_005EDD00[i].flags & 1) {
                    regs = 0xE;
                    g[0] = ((u64)0x8572 << 45 | 0x8000);
                } else {
                    regs = 0xE;
                    g[0] = ((u64)0x857A << 45 | 0x8000);
                }
                ((u64 *)pkt.p)[1] = regs;
                pkt.gif = (u64 *)pkt.p;
                pkt.p += 16;
            }
            asm volatile("" ::: "memory");
            AD(0, 0x3F);
            AD(0, 6);
            AD(0x61, 0x14);
            AD(0x71001, 0x47);
            AD(((s64)0x1212303012123030), 0x44);
            if (D_005EDD00[i].flags & 2)
                AD(0x48, 0x42);
            else
                AD(0x44, 0x42);

            for (; i < D_003F7E94; i++) {
                Spr *e = &D_005EDD00[i];
                if (e->tex != tex || (s16)e->flags != sel)
                    continue;
                e->tex = 0;
                if (room(pkt.p) >= 0x1770) {
                    s32 ix, iy, iz, sz;
                    f32 fx, fy;

                    v3_set(&v, 0.0f, 0.0f, 0.0f);
                    sz = 0;
                    fy = v.x;
                    ix = 0;
                    iy = 0;
                    iz = 0;
                    fx = fy;
                    if (e->flags & 8) {
                        fx = e->pos.x;
                        fy = e->pos.y;
                        v = e->pos;
                        fx *= screen_width() / 640.0f;
                        fy *= FUN_0031c488() / 448.0f;
                        fx -= screen_width() >> 1;
                        fy -= FUN_0031c488() >> 1;
                    } else {
                        f32 w, q, qz;

                        v3_set(&axis, D_006BC800.m[2], D_006BC800.m[5], D_006BC800.m[8]);
                        v3_mul(&off, &axis, e->depth);
                        v3_sub(&tmp, &e->pos, &off);
                        v = tmp;
                        w = matrix_transform_point_w(&v, &D_006BC830, &v) + e->depth;
                        if (w < 20.0f || __builtin_fabsf(v.x) > w * 700.0f || __builtin_fabsf(v.y) > w * 300.0f)
                            continue;
                        q = 1.0f / w;
                        qz = EE_DIV(1.0f, w - e->depth);
                        v.x *= q;
                        v.y *= q;
                        v.z *= qz;
                        ix = (s32)(v.x * 16.0f) + 0x8000;
                        iy = (s32)(v.y * 16.0f) + 0x8000;
                        sz = (s32)(e->size * 16.0f * q);
                        iz = EE_INT(v.z * 16.0f);
                    }

                    pkt_rgbaq(&pkt, rgba8(e->r, e->g, e->b, e->a), 0.0f);

                    if (e->flags & 8) {
                        f32 hw = tex->w * 0.5f;
                        f32 hh = tex->h * 0.5f;
                        s32 half = tex->h >> 1;
                        s32 px, py;
                        f32 kx = 25.6f;
                        f32 ky = 18.285715f;

                        if (e->flags & 1) {
                            f32 a = FUN_00142c98(e->angle) * tex->w;
                            f32 b = FUN_00142d50(e->angle) * tex->h;

                            AD(0x100010, 3);
                            px = gs(fx + (-hw * a - hh * -b), kx);
                            py = gs(fy + (-hw * b - hh * a), ky);
                            AD(xyz(px, py, iz), 5);
                            AD((half - 1) << 20 | 0x10, 3);
                            px = gs(fx + (-hw * a + hh * -b), kx);
                            py = gs(fy + (-hw * b + hh * a), ky);
                            AD(xyz(px, py, iz), 5);
                            AD((tex->w - 1) << 4 | 0x100000, 3);
                            px = gs(fx + (hw * a - hh * -b), kx);
                            py = gs(fy + (hw * b - hh * a), ky);
                            AD(xyz(px, py, iz), 5);
                            AD((tex->w - 1) << 4 | (half - 1) << 20, 3);
                            px = gs(fx + (hw * a + hh * -b), kx);
                            py = gs(fy + (hw * b + hh * a), ky);
                            AD(xyz(px, py, iz), 5);
                        } else {
                            AD(0x100010, 3);
                            px = gs(ix - hw, kx);
                            py = gs(iy - hh, ky);
                            AD(xyz(px, py, iz), 5);
                            AD((tex->w - 1) << 4 | (half - 1) << 20, 3);
                            px = gs(ix + hw, kx);
                            py = gs(iy + hh, ky);
                            AD(xyz(px, py, iz), 5);
                        }
                    } else if (e->flags & 1) {
                        s32 a = (s32)(FUN_00142c98(e->angle) * sz);
                        s32 b = (s32)(FUN_00142d50(e->angle) * sz);

                        AD(0x100010, 3);
                        AD(xyz(ix - ACROSS(a, 2), iy - b, iz), 0xD);
                        AD((tex->w - 1) << 4 | 0x100000, 3);
                        AD(xyz(ix + ACROSS(b, 2), iy - a, iz), 0xD);
                        AD((tex->h - 1) << 20 | 0x10, 3);
                        AD(xyz(ix - ACROSS(b, 2), iy + a, iz), 5);
                        AD((tex->w - 1) << 4 | (tex->h - 1) << 20, 3);
                        AD(xyz(ix + ACROSS(a, 2), iy + b, iz), 5);
                    } else {
                        AD(0x100010, 3);
                        AD(xyz(ix - ACROSS(sz, 2), iy - sz, iz), 5);
                        AD((tex->w - 1) << 4 | (tex->h - 1) << 20, 3);
                        AD(xyz(ix + ACROSS(sz, 2), iy + sz, iz), 5);
                    }
                }
            }

            AD(((s64)0x3131757531317575), 0x44);
            pkt_gifend(&pkt);
            pkt_align0(&pkt);
            pkt_close(&pkt);
            pkt_ret(&pkt);
            {
                u8 *start = D_003FAA68;
                D_003FAA68 = pkt.p;
                dma_list_add(start, mode, tex, 0, 0);
            }
        }
        if (kind != 0)
            return;
    }
    D_003F7E94 = 0;
}
