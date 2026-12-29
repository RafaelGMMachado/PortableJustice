/* FUN_0017eb70: sombras do personagem. Monta o pacote DMA/VIF/GIF: limpa o alvo, desenha cada modelo
 * de D_005CE748 visto de cima e projeta o resultado no chão em um quadrado texturizado; envia com
 * FUN_0011a3e0. Métodos inline = classe do g++ (os mesmos de FUN_00180560). */
#include "../include/function_names.h"
asm(".extern D_003F7D38, 4");
asm(".extern D_003F7D40, 4");
asm(".extern D_003F7D44, 4");
asm(".extern D_003F7D48, 4");
asm(".extern D_003FAF00, 4");
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat4 { f32 m[16]; } Mat4;
typedef struct Mat34 { f32 m[9]; V3 pos; } Mat34;
typedef struct Off { s8 x, y, z; } Off;
typedef struct Key { s8 bit, pad; u16 end; } Key;

typedef struct Pkt {
    u8 *p;      /* 0x0 */
    u64 *tag;   /* 0x4 */
    u64 *gif;   /* 0x8 */
    u32 *vif;   /* 0xC */
} Pkt;

typedef struct Model { char p0[0x30]; u16 f30; char p32[0x2E]; u16 f60; } Model;
struct Ent { s64 mask; s32 tex; Model *obj; };
typedef struct Strip { char p0[0xA]; s16 fA; s16 fC; } Strip;

extern u8 *D_003FAA68;
extern s32 D_003FAA6C;
extern s32 D_003FAA74;
extern s32 D_003FAA78;
extern f32 D_003F7D38;
extern f32 D_003F7D40;
extern f32 D_003F7D44;
extern s32 D_003F7D48;
extern s32 D_003FAF00;
extern s32 D_003F72B0;
extern s32 D_003F72BC;
extern s32 D_003F72C0;
extern struct Ent D_005CE748[];
extern V3 D_005CE728;
extern char D_005CE708[];
extern char D_003D1A80[];
extern char D_003D1A90[];
extern char D_003A5780[];
extern Mat34 D_006BC800;
extern Mat4 D_006BC830;

extern void *lib_memset(void *, s32, s32);
extern void FUN_00173350(BYREF(V3), Off *);
extern void FUN_00107fc8(Pkt *, s32);
extern void FUN_001421f0(Mat4 *, f32);
extern void FUN_00142260(Mat4 *, f32, f32, f32);
extern f32 matrix_transform_point_w(V3 *, Mat4 *, BYREF(V3));
extern void FUN_00177078(void *, void *, void *);
extern s32 FUN_00177090(void *);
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
static inline void pkt_mscal(Pkt *k, s32 a) { pkt_u32(k, a | 0x14000000); }
static inline void pkt_f32(Pkt *k, f32 x)
{
    f32 *q = (f32 *)k->p;
    *q = x;
    k->p = (u8 *)(q + 1);
}

static inline void pkt_rgbaq(Pkt *k, u32 c, f32 q)
{
    *(u32 *)k->p = c;
    ((f32 *)k->p)[1] = q;
    ((u64 *)k->p)[1] = 1;
    k->p += 16;
}
static inline void pkt_st(Pkt *k, f32 s, f32 t)
{
    ((f32 *)k->p)[0] = s;
    ((f32 *)k->p)[1] = t;
    ((u64 *)k->p)[1] = 2;
    k->p += 16;
}

static inline void pkt_ref(Pkt *k, void *a, s32 n)
{
    u64 v = (u64)(__SIZE_TYPE__)a << 32;
    v |= 0x30000000;
    v |= n;
    ((u64 *)k->p)[0] = v;
    ((u64 *)k->p)[1] = 0;
    k->tag = (u64 *)k->p;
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
static inline void pkt_gifend64(Pkt *k)
{
    *k->gif |= (s64)(((u64 *)k->p - k->gif) - 2) >> 1;
    { u8 *e = k->p - 4; *k->vif |= (e - (u8 *)k->vif) >> 4; }
}
static inline void pkt_close(Pkt *k)
{
    *k->tag = ((((u64 *)k->p - k->tag) - 2) >> 1) | 0x10000000;
}

static inline u64 gs_scissor(s32 x0, s32 x1, s32 y0, s32 y1)
{
    return (u64)x0 | (u64)x1 << 16 | (u64)y0 << 32 | (u64)y1 << 48;
}
static inline u64 gs_tex0(s32 tbp, s32 tbw, s32 psm, s32 tw, s32 th, s32 cld)
{
    return tbp | tbw << 14 | psm << 20 | tw << 26 | (u64)th << 30 | (u64)cld << 61;
}
static inline u64 gs_frame(s64 fbp, s64 fbw, s64 psm)
{
    return fbp | fbw << 16 | psm << 24;
}
static inline u32 rgba(u32 r, u32 g, u32 b, u32 a)
{
    return r | g << 8 | b << 16 | a << 24;
}

static inline void mzero(void *m) { lib_memset(m, 0, 0x40); }
static inline s64 bit(s32 n) { return (s64)1 << n; }
static inline const s32 *imax(const s32 *a, const s32 *b) { return *a < *b ? b : a; }
static inline void v3_set(V3 *o, f32 x, f32 y, f32 z) { o->x = x; o->y = y; o->z = z; }
static inline void v3_mul(V3 *o, const V3 *a, f32 s) { v3_set(o, a->x * s, a->y * s, a->z * s); }

static inline u32 rgba8(u8 r, u8 g, u8 b, u8 a) { return r | g << 8 | b << 16 | a << 24; }
#define RGBA80 rgba8(c, c >> 8, c >> 16, 0x80)

/* um canto do quadrado: afasta 12 da câmera ao longo do eixo dela, projeta e grava ST, RGBAQ e XYZ2 */
#define CORNER(AX, X, Y, S, T)                                                              \
    {                                                                                       \
        f32 w, q;                                                                           \
        s32 ix, iy, iz;                                                                     \
        v3_set(&v, X, Y, h);                                                            \
        v3_set(&AX, D_006BC800.m[2], D_006BC800.m[5], D_006BC800.m[8]);                 \
        v3_mul(&off, &AX, 12.0f);                                                       \
        v3_set(&v, v.x - off.x, v.y - off.y, v.z - off.z);                              \
        w = FUN_00142558(&out, &u.m, BYREF_ARG(v));                                         \
        q = 1.0f / (w + 12.0f);                                                             \
        pkt_st(&pkt, S, T);                                                                 \
        pkt_rgbaq(&pkt, RGBA80, q);                                                         \
        ix = (s32)(out.x * q * 16.0f) + 0x8000;                                             \
        iy = (s32)(out.y * q * 16.0f) + 0x8000;                                             \
        iz = (s32)(out.z / w * 16.0f);                                                      \
        if (iz < 0 || ix < 0 || ix > 0xFFFF || iy < 0 || iy > 0xFFFF)                       \
            ok = 0;                                                                         \
        AD((u64)ix | (u64)iy << 16 | (u64)iz << 32, 5);                                     \
    }

s32 FUN_0017eb70(f32 h, s32 ctx, Mat34 *at, s8 all)
{
    Pkt pkt;
    Off t[4];
    V3 pos;
    s32 tz[2];
    union { Mat4 m; struct { Key k; char pad[12]; Key k2; } s; } u;
    V3 out;
    V3 v;
    V3 off;
    V3 ax;
    V3 ax2;
    s32 d;
    s32 i;

    if (!D_003F7D48)
        return 0;
    pkt.p = D_003FAA68;
    pkt_begin(&pkt);
    pkt_u32(&pkt, 0x11000000);
    pkt_alignC(&pkt);
    pkt_gif(&pkt);
    AD(0, 0x3F);
    AD(0, 6);
    AD(0x2020000, 0x4D);
    AD(0x31001, 0x48);
    AD((u64)0x7C00 << 32 | 0x7C00, 0x19);
    AD((u64)0x7F0000 << 32 | 0x7F0000, 0x41);
    AD((u64)0x12123030 << 32 | 0x12123030, 0x44);
    AD(gs_tex0(D_003FAA78 >> 8, 1, 0, 5, 5, 1), 7);
    AD(1, 0x15);
    AD((u64)0x80 << 32 | 0x68, 0x43);
    AD(0x51001, 0x47);
    AD((u64)0x80 << 32 | 0xA1, 0x42);
    pkt_gifend(&pkt);
    pkt_close(&pkt);
    v3_set(&pos, at->pos.x, at->pos.y, at->pos.z);
    FUN_00173350(BYREF_ARG(pos), t);
    d = 1;
    if (all) {
        for (i = 0; i < 4; i++) {
            tz[0] = t[i].z;
            d = *imax(&d, tz);
        }
    }
    for (i = 0; i < 4; i++) {
        f32 dx, dy;
        if (t[i].z >= d) {
        s32 prev;
        s32 j;

        dx = -t[i].x * 0.0078125f;
        dy = -t[i].y * 0.0078125f;
        pkt_begin(&pkt);
        pkt_alignC(&pkt);
        pkt_gif(&pkt);
        pkt_rgbaq(&pkt, 0x80000000, 0.0f);
        AD(0x206, 0);
        AD(0x7C007C00, 5);
        AD(0x84008000, 5);
        AD(0x7C008000, 5);
        AD(0x84008400, 5);
        pkt_rgbaq(&pkt, 0x80808080, 0.0f);
        pkt_gifend(&pkt);
        pkt_u32(&pkt, 0x13000000);
        pkt_align0(&pkt);
    pkt_close(&pkt);
        prev = 1;
        for (j = 0; j < D_003F7D48; j++) {
            s32 tex = 0;
            Model *o = D_005CE748[j].obj;
            if (D_005CE748[j].tex) {
                tex = 1;
                FUN_00107fc8(&pkt, D_005CE748[j].tex);
            }
            mzero(&u.m);
            u.m.m[15] = 1.0f;
            u.m.m[0] = at->m[0];
            u.m.m[1] = at->m[1];
            u.m.m[2] = at->m[2];
            u.m.m[3] = 0.0f;
            u.m.m[4] = at->m[3];
            u.m.m[5] = at->m[4];
            u.m.m[6] = at->m[5];
            u.m.m[7] = 0.0f;
            u.m.m[10] = at->m[8];
            u.m.m[11] = 0.0f;
            u.m.m[12] = 526336.0f;
            u.m.m[13] = 526336.0f;
            u.m.m[14] = 0.0f;
            u.m.m[8] = at->m[6] + dx * 0.3333333f;
            u.m.m[9] = at->m[7] + dy * 0.3333333f;
            FUN_001421f0(&u.m, D_003F7D40 * 1.5f);
            pkt_begin(&pkt);
            pkt_u32(&pkt, 0x13000000);
            pkt_u32(&pkt, 0x4000300);
            pkt_u32(&pkt, 0x6C054300);
            pkt_f32(&pkt, u.m.m[0]);
            pkt_f32(&pkt, u.m.m[1]);
            pkt_f32(&pkt, u.m.m[2]);
            pkt_f32(&pkt, u.m.m[3]);
            pkt_f32(&pkt, u.m.m[4]);
            pkt_f32(&pkt, u.m.m[5]);
            pkt_f32(&pkt, u.m.m[6]);
            pkt_f32(&pkt, u.m.m[7]);
            pkt_f32(&pkt, u.m.m[8]);
            pkt_f32(&pkt, u.m.m[9]);
            pkt_f32(&pkt, u.m.m[10]);
            pkt_f32(&pkt, u.m.m[11]);
            pkt_f32(&pkt, u.m.m[12]);
            pkt_f32(&pkt, u.m.m[13]);
            pkt_f32(&pkt, u.m.m[14]);
            pkt_f32(&pkt, u.m.m[15]);
            pkt_u32(&pkt, 0x8000);
            pkt_u32(&pkt, 0x41AB4000);
            pkt_u32(&pkt, 0x5353);
            pkt_u32(&pkt, 0);
            pkt_u32(&pkt, 0x60014305);
            pkt_f32(&pkt, D_003F7D40 * 0.008f);
            pkt_mscal(&pkt, tex ? 0x2C : 0x2E);
            pkt_u32(&pkt, 0x13000000);
            pkt_align0(&pkt);
    pkt_close(&pkt);
            if (o->f30 == 0) {
                u8 *r = (u8 *)o + o->f60 * 16;
                pkt_ref(&pkt, r + 16, *(s32 *)r);
            } else {
                s64 mask = D_005CE748[j].mask;
                s8 *q = (s8 *)o + o->f30 * 16;
                u8 *base = (u8 *)o + o->f60 * 16;
                s32 cnt = *q;
                Key *ks = (Key *)(q + 1);
                s32 n;
                base += 16;
                for (n = 0; n < cnt; n++) {
                    u.s.k = ks[n];
                    if (u.s.k.bit == -1 || (mask & bit(u.s.k.bit))) {
                        s32 st = 0;
                        Strip *sp;
                        s32 a;
                        if (n) {
                            u.s.k2 = ks[n - 1];
                            st = u.s.k2.end;
                        }
                        sp = (Strip *)(st * 8 + (__SIZE_TYPE__)base);
                        a = sp->fC;
                        if ((a & 1) == (prev & 1))
                        {
                            /* asm vazio (sem código): atrasa 1 ciclo o movz, que sai depois do li 3 */
                            char *z = D_003A5780, *y = D_003A5780 + 0x30;
                            asm("" : "=r"(y) : "0"(y));
                            if (!prev)
                                z = y;
                            pkt_ref(&pkt, z, 3);
                        }
                        pkt_ref(&pkt, sp, (u.s.k.end - st) >> 1);
                        prev = sp->fA;
                    }
                }
            }
        }
        {
        u64 *prim;
        u32 c;
        pkt_begin(&pkt);
        pkt_u32(&pkt, 0x13000000);
        pkt_alignC(&pkt);
        pkt_gif(&pkt);
        AD(0, 0x3F);
        {
            f32 a = t[i].z;
            c = rgba((s32)((2.0f - D_005CE728.x * 0.0078125f) * a * D_003F7D38),
                     (s32)((2.0f - D_005CE728.y * 0.0078125f) * a * D_003F7D38),
                     (s32)((2.0f - D_005CE728.z * 0.0078125f) * a * D_003F7D38), 0xFF);
        }
        pkt_rgbaq(&pkt, RGBA80, 0.0f);
        prim = (u64 *)pkt.p;
        AD(0x54, 0);
        {
        s32 ok = 1;
        mzero(&u.m);
        u.m = D_006BC830;
        {
            f32 dz = at->pos.z - h;
            FUN_00142260(&u.m, at->pos.x + dx * dz / 3.0f, at->pos.y + dy * dz / 3.0f, 0.0f);
        }
        v3_set(&out, 0.0f, 0.0f, 0.0f);
        CORNER(ax, -D_003F7D44, -D_003F7D44, q * 0.000001f, q * 0.000001f)
        CORNER(ax2, -D_003F7D44, D_003F7D44, q * 0.000001f, q * 0.999999f)
        CORNER(ax, D_003F7D44, -D_003F7D44, q * 0.999999f, 0.000001f)
        CORNER(ax, D_003F7D44, D_003F7D44, q * 0.999999f, q * 0.999999f)
        if (!ok)
            *prim = 0x50;
        }
        pkt_gifend64(&pkt);
        pkt_align0(&pkt);
        pkt_close(&pkt);
        }
        }
    }
    pkt_begin(&pkt);
    pkt_alignC(&pkt);
    pkt_gif(&pkt);
    AD(gs_frame((s64)D_003FAA6C >> 13, 0x14, 2), 0x4D);
    AD(0x50013, 0x48);
    AD(gs_tex0(D_003FAA74 >> 8, 2, 0, 7, 7, 1), 7);
    AD((u64)0x31317575 << 32 | 0x31317575, 0x44);
    AD(0x61, 0x15);
    AD((u64)D_003F72B0 << 32 | 0x5800, 0x19);
    AD(gs_scissor(0, 0x4FF, D_003F72BC, D_003F72C0), 0x41);
    pkt_gifend(&pkt);
    pkt_align0(&pkt);
    pkt_close(&pkt);
    {
        s64 x = *pkt.tag;
        if (((x >> 28) & 7) == 1) {
            *pkt.tag = (x & ~0x70000000) | 0x60000000;
        } else {
            AD(0x60000000, 0);
            pkt.tag = 0;
        }
    }
    if (!D_003FAF00) {
        FUN_00177078(D_005CE708, D_003D1A80, D_003D1A90);
        D_003FAF00 = 1;
    }
    {
        u8 *old = D_003FAA68;
        D_003FAA68 = pkt.p;
        return dma_list_add(old, ctx, FUN_00177090(D_005CE708), 0, 0x10);
    }
}
