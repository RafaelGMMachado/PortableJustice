/* FUN_0018ef40: desenha as linhas de D_005EFD00 (duas pontas com cor propria) num pacote DMA/GIF
 * e o entrega a FUN_0011a3e0. Mesmos inlines de pacote da FUN_0018cfc0.
 * Os vetores v0, v1, t0..t3 sao compartilhados pelas duas projecoes: e o layout de pilha do original
 * (o temporario da primeira ponta e o proprio vetor da segunda). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat4 { f32 m[16]; } Mat4;
typedef struct Mat34 { f32 m[12]; } Mat34;

typedef struct Pkt {
    u8 *p;      /* 0x0 */
    u64 *tag;   /* 0x4 */
    u64 *gif;   /* 0x8 */
    u32 *vif;   /* 0xC */
} Pkt;

typedef struct Line {
    V3 a;                   /* 0x00 */
    V3 b;                   /* 0x0C */
    u8 r0, g0, b0, a0;      /* 0x18 */
    u8 r1, g1, b1, a1;      /* 0x1C */
    f32 depth;              /* 0x20 */
} Line;

extern u8 *D_003FAA68;
extern s32 D_003FAFAC;
extern Line D_005EFD00[];
extern Mat34 D_006BC800;
extern Mat4 D_006BC830;

extern f32 matrix_transform_point_w(V3 *, Mat4 *, V3 *);
extern s32 dma_list_add(u8 *, s32, s32, s32, s32);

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
static inline void v3_set(V3 *o, f32 x, f32 y, f32 z) { o->x = x; o->y = y; o->z = z; }
static inline void v3_mul(V3 *o, const V3 *a, f32 s) { v3_set(o, a->x * s, a->y * s, a->z * s); }
static inline V3 *v3_sub(V3 *o, const V3 *a, const V3 *b) { v3_set(o, a->x - b->x, a->y - b->y, a->z - b->z); return o; }

static inline u32 rgba8(u8 r, u8 g, u8 b, u8 a) { return r | g << 8 | b << 16 | a << 24; }
static inline u64 xyz(s32 x, s32 y, s32 z) { return (s64)x | (s64)y << 16 | (s64)z << 32; }

/* ponto recuado de depth ao longo do eixo de visao da camera */
static inline void pull(V3 *o, const V3 *p, f32 depth, V3 *tmp, V3 *off, V3 *axis)
{
    v3_set(axis, D_006BC800.m[2], D_006BC800.m[5], D_006BC800.m[8]);
    v3_mul(off, axis, depth);
    *o = *v3_sub(tmp, p, off);
}

static inline s32 gs(f32 x) { return (s32)(x * 16.0f) + 0x8000; }
static inline u64 vxyz(const V3 *v) { return xyz(gs(v->x), gs(v->y), (s32)(v->z * 16.0f)); }

void FUN_0018ef40(void)
{
    Pkt pkt;
    V3 v0, v1, t0, t1, t2, t3;
    s32 i;

    if (D_003FAFAC == 0)
        return;

    pkt.p = D_003FAA68;
    pkt_begin(&pkt);
    pkt_u32(&pkt, 0x11000000);
    pkt_alignC(&pkt);
    pkt_vif(&pkt);
    ((u64 *)pkt.p)[0] = ((u64)0x8326 << 45 | 0x8000);
    pkt_gif(&pkt);
    AD(0, 0x3F);
    AD(0x71001, 0x47);
    AD(0x48, 0x42);

    for (i = 0; i < D_003FAFAC; i++) {
        Line *e = &D_005EFD00[i];
        f32 w0, q0;

        v3_set(&v0, 0.0f, 0.0f, 0.0f);
        pull(&v0, &e->a, e->depth, &v1, &t0, &t1);
        w0 = matrix_transform_point_w(&v0, &D_006BC830, &v0) + e->depth;
        if (w0 < 20.0f || __builtin_fabsf(v0.x) > w0 * 1400.0f || __builtin_fabsf(v0.y) > w0 * 1000.0f)
            continue;
        q0 = 1.0f / w0;
        v0.x *= q0;
        v0.y *= q0;
        v0.z *= q0;
        {
            f32 w1, q1;

            v3_set(&v1, 0.0f, 0.0f, 0.0f);
            pull(&v1, &e->b, e->depth, &t0, &t2, &t3);
            w1 = matrix_transform_point_w(&v1, &D_006BC830, &v1) + e->depth;
            if (w1 < 20.0f || __builtin_fabsf(v1.x) > w1 * 1400.0f || __builtin_fabsf(v1.y) > w1 * 1000.0f)
                continue;
            q1 = 1.0f / w1;
            v1.x *= q1;
            v1.y *= q1;
            v1.z *= q1;

            {
                /* as duas pontas sao convertidas antes de gravar a primeira */
                u64 q0 = vxyz(&v0);
                u64 q1 = vxyz(&v1);

                pkt_rgbaq(&pkt, rgba8(e->r0, e->g0, e->b0, e->a0), 0.0f);
                AD(q0, 5);
                pkt_rgbaq(&pkt, rgba8(e->r1, e->g1, e->b1, e->a1), 0.0f);
                AD(q1, 5);
            }
        }
    }

    pkt_gifend(&pkt);
    pkt_align0(&pkt);
    pkt_close(&pkt);
    pkt_ret(&pkt);
    {
        u8 *start = D_003FAA68;
        D_003FAA68 = pkt.p;
        dma_list_add(start, 4, 0, 0, 0);
    }
    D_003FAFAC = 0;
}
