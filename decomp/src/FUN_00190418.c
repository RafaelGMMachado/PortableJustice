/* FUN_00190418: monta o pacote DMA/VIF/GIF das partículas e o entrega à FUN_0011a3e0.
 * Métodos inline = classe de pacote do g++ (os mesmos da FUN_0017eb70). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Mat4 { f32 m[16]; } Mat4;
typedef struct Mat34 { f32 m[12]; } Mat34;

typedef struct Pkt {
    u8 *p;      /* 0x0 */
    u64 *tag;   /* 0x4 */
    u64 *gif;   /* 0x8 */
    u32 *vif;   /* 0xC */
} Pkt;

typedef struct Scroll { s32 u; s32 f4; char p8[8]; s32 v; char p14[0x2C]; } Scroll;
typedef struct Emitter { char p0[0x1000]; Mat34 world; s32 active; char p1034[4]; } Emitter;

extern u8 *D_003FAA68;
extern u8 *D_003FAA64;
extern s32 D_003F7318;
extern s32 D_003F736C;
extern s32 D_003F7E94;
extern s8 D_003F7D90;
extern s8 D_003F8534;
extern f32 D_003F8594;
extern u16 D_003FAFA8;
extern s32 D_005ECC60[];
extern char D_005EDC60[];
extern Emitter D_005F4558[16];
extern s32 D_00656C00[32];
extern Scroll D_00656C80[32];

extern void *lib_memset(void *, s32, u32);
extern void matrix_projection(Mat4 *, f32, f32, f32, f32, f32, f32, f32);
extern void FUN_00141430(Mat4 *, void *, void *);
extern void FUN_00141618(Mat34 *, Mat34 *, void *);
extern s32 game_is_paused(void);
extern s32 FUN_00177090(void *);
extern s32 dma_list_add(u8 *, s32, s32, s32, s32);
extern void particles_draw_refraction(void *);
extern void face_sprites_draw(s32);
extern void FUN_0018ef40(void);
extern void trails_draw_all(void);
extern void FUN_00190028(Pkt *, void *);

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
static inline void pkt_f32(Pkt *k, f32 x)
{
    *(*(f32 **)&k->p)++ = x;
}
static inline void pkt_mat(Pkt *k, Mat4 *m)
{
    pkt_f32(k, m->m[0]);
    pkt_f32(k, m->m[1]);
    pkt_f32(k, m->m[2]);
    pkt_f32(k, m->m[3]);
    pkt_f32(k, m->m[4]);
    pkt_f32(k, m->m[5]);
    pkt_f32(k, m->m[6]);
    pkt_f32(k, m->m[7]);
    pkt_f32(k, m->m[8]);
    pkt_f32(k, m->m[9]);
    pkt_f32(k, m->m[10]);
    pkt_f32(k, m->m[11]);
    pkt_f32(k, m->m[12]);
    pkt_f32(k, m->m[13]);
    pkt_f32(k, m->m[14]);
    pkt_f32(k, m->m[15]);
}

/* endereço e tamanho em 64 bits, id e qwc em dois `or` separados: assim o original monta o tag */
static inline void pkt_ref(Pkt *k, u64 a, u64 n)
{
    u64 v = a << 32;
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
static inline void pkt_gif(Pkt *k, s32 n)
{
    pkt_u32(k, 0x50000000 | n);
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

static inline void mat_clear(Mat4 *m)
{
    lib_memset(m, 0, 0x40);
}
static inline void m34_clear(Mat34 *m)
{
    lib_memset(m, 0, 0x30);
}
static inline s32 pkt_free(void)
{
    return D_003F7318 - ((D_003FAA68 - D_003FAA64) >> 3);
}

void particles_draw(void *view)
{
    Mat4 proj;
    Pkt pkt;
    Mat4 m;
    s32 i;
    s32 j;

    if (D_003F7D90 == 0)
        return;
    if (D_003F8534 == 0)
        return;

    trails_draw_all();
    if (game_is_paused() == 0) {
        for (i = 0; i < 32; i++) {
            if (D_00656C00[i] != -1) {
                Scroll *s = &D_00656C80[i];
                s32 kind = s->f4 >> 9;
                if ((((D_003F736C ^ 1) & 1) && (u32)(kind - 1) < 2) || kind == 4) {
                    s->u += 0x200;
                    s->v += 0x200;
                    if (s->u >= 0x2000) {
                        s->u -= 0x2000;
                        s->v -= 0x2000;
                    }
                }
            }
        }
    }

    face_sprites_draw(1);
    lib_memset(&proj, 0, 0x40);
    pkt.p = D_003FAA68;
    matrix_projection(&proj, 1.0f, 0.46666667f, D_003F8594, 1.0f, 4095.9375f, 18.0f, 1800.0f);
    proj.m[0] *= 0.00125f;
    proj.m[5] *= 0.0025f;
    proj.m[10] *= 0.0004882887f;
    proj.m[14] *= 0.0004882887f;
    proj.m[10] -= 1.0f;

    pkt_begin(&pkt);
    pkt_u32(&pkt, 0x11000000);
    pkt_alignC(&pkt);
    pkt_gif(&pkt, 6);
    AD(0, 0x3F);
    AD(0, 6);
    AD(1, 0x14);
    AD(0x71001, 0x47);
    AD(((s64)0x1212303012123030), 0x44);
    pkt_gifend(&pkt);
    pkt_u32(&pkt, 0x13000000);
    pkt_u32(&pkt, 0x6C8AC000);
    {
        mat_clear(&m);
        FUN_00141430(&m, view, &proj);
        pkt_mat(&pkt, &m);
    }
    pkt_u32(&pkt, 0x20);
    pkt_u32(&pkt, 0);
    pkt_u32(&pkt, 0);
    pkt_f32(&pkt, (f32)(s16)D_003FAFA8);
    pkt_f32(&pkt, 800.0f);
    pkt_f32(&pkt, 400.0f);
    pkt_f32(&pkt, 2.3058078e18f);
    pkt_f32(&pkt, 1.0f);
    pkt_f32(&pkt, 526336.0f);
    pkt_f32(&pkt, 526336.0f);
    pkt_f32(&pkt, 3.9199296e19f);
    pkt_u32(&pkt, 0);
    pkt_u32(&pkt, 0x801E);
    pkt_u32(&pkt, 0x50AB4000);
    pkt_u32(&pkt, 0x43431);
    pkt_u32(&pkt, 0);
    pkt_u32(&pkt, 0x801E);
    pkt_u32(&pkt, 0x4024C000);
    pkt_u32(&pkt, 0x4141);
    pkt_u32(&pkt, 0);
    pkt_u32(&pkt, 0);
    pkt_u32(&pkt, 0);
    pkt_close(&pkt);

    pkt_ref(&pkt, (u64)(__PTRDIFF_TYPE__)D_00656C80, 0x80);

    pkt_begin(&pkt);
    pkt_u32(&pkt, 0x14000014);
    pkt_u32(&pkt, 0x10000000);
    pkt_align0(&pkt);
    pkt_close(&pkt);

    FUN_00190028(&pkt, D_005ECC60);

    for (j = 0; j < 16; j++) {
        if (D_005F4558[j].active) {
            Mat34 w;
            mat_clear(&m);
            m34_clear(&w);
            FUN_00141618(&w, &D_005F4558[j].world, view);
            FUN_00141430(&m, &w, &proj);
            pkt_begin(&pkt);
            pkt_u32(&pkt, 0x6C04C000);
            pkt_mat(&pkt, &m);
            pkt_u32(&pkt, 0x1400004A);
            pkt_u32(&pkt, 0x10000000);
            pkt_align0(&pkt);
            pkt_close(&pkt);
            FUN_00190028(&pkt, &D_005F4558[j]);
        }
    }

    {
        mat_clear(&m);
        FUN_00141430(&m, view, &proj);
        pkt_begin(&pkt);
        pkt_u32(&pkt, 0x6C04C000);
        pkt_mat(&pkt, &m);
        pkt_u32(&pkt, 0x1400004A);
        pkt_u32(&pkt, 0x10000000);
        pkt_align0(&pkt);
        pkt_close(&pkt);
    }

    if (pkt_free() >= 0xBB8) {
        pkt_begin(&pkt);
        pkt_alignC(&pkt);
        pkt_gif(&pkt, 3);
        AD(((s64)0x3131757531317575), 0x44);
        AD(0x61, 0x14);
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
        {
            u8 *old = D_003FAA68;
            D_003FAA68 = pkt.p;
            dma_list_add(old, 4, FUN_00177090(D_005EDC60), 0, 0);
        }
        if (pkt_free() < 0xBB8) {
            D_003F7E94 = 0;
        } else {
            face_sprites_draw(0);
            if (pkt_free() >= 0xBB8) {
                FUN_0018ef40();
                if (pkt_free() >= 0x1770)
                    particles_draw_refraction(view);
            }
        }
    }
}
