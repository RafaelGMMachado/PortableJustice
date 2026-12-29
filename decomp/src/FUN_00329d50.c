/* Triangula e desenha uma forma do Flash com a cor interpolada (morph). Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    f32 m00, m01, m10, m11, tx, ty;
} Xform;

typedef struct {
    /* 0x00 */ u8 *p;
    char pad04[12];
} Draw;

extern Xform D_006D18B8;

/* Par A+D do GIF: valor e registrador do GS. */
static inline void put_ad(Draw *d, u64 value, u64 reg)
{
    ((u64 *)d->p)[0] = value;
    ((u64 *)d->p)[1] = reg;
    d->p += 16;
}

static inline void put_xyz(Draw *d, f32 *v)
{
    s32 y = D_006D18B8.ty + (v[0] * D_006D18B8.m10 + v[1] * D_006D18B8.m11);
    s32 x = D_006D18B8.tx + (v[0] * D_006D18B8.m00 + v[1] * D_006D18B8.m01);

    put_ad(d, (u64)((x << 5) + 0x8000) | ((u64)((y << 4) + 0x8000) << 16) | ((u64)0xA000 << 20), 5);
}

typedef struct {
    /* 0x00 */ f32 x, y;
    char pad08[0x18];
} Vert; /* 0x20 */

typedef struct {
    Vert v[3];
} Tri; /* 0x60 */

typedef struct {
    f64 x, y;
} DVec;

typedef struct {
    s32 v[3];
} Index3;

typedef struct {
    char pad000[0x18];
    /* 0x018 */ char area[0x10];
    /* 0x028 */ s32 clip;
    char pad02C[0x14];
    /* 0x040 */ f32 ratio;
    char pad044[0xC];
    /* 0x050 */ u16 hasFill;
    /* 0x052 */ u16 hasLine;
    char pad054[4];
    /* 0x058 */ u64 fill0;
    /* 0x060 */ u64 fill1;
    /* 0x068 */ u64 line0;
    /* 0x070 */ u64 line1;
    char pad078[0x158];
    /* 0x1D0 */ Tri *tris;
} Morph;

extern DVec D_006D42D0[];
extern Index3 D_006D4AD0[];
extern u64 D_006D50D0[];
extern u8 *D_003FAA68;

extern f32 lib_dptofp(f64 v); /* double -> float */
extern s32 FUN_003306b0(s32 n, DVec *v);
extern void FUN_00330710(s32 n, DVec *v, u64 *colors);
extern void FUN_003446c0(s32 n, DVec *v, Index3 *out);
extern void FUN_0033f940(u64 color, u8 *a, u8 *r, u8 *g, u8 *b);
extern s64 FUN_003280d8(void *ctx, s64 *color, s32 flag);
#ifdef __mips__
extern s64 FUN_00327f90(void *ctx, s64 color);
#else
extern s32 FUN_00327f90(void *ctx, int color);
#endif
#ifdef __mips__
extern s64 FUN_0033f980(s64 color);
#else
extern unsigned int FUN_0033f980(s64 color);
#endif
extern void flash_set_scissor(Draw *d, s32 clip, void *area);
extern void FUN_0033fbc0(Draw *d, void *area, s32 clip);
extern void FUN_00329810(void *m);

static inline Vert *vert_at(Tri *tris, s32 t, s32 i)
{
    return (Vert *)(t * sizeof(Tri) + (__SIZE_TYPE__)tris + i * sizeof(Vert));
}

static inline Vert *vert_of(Tri *tris, s32 t, s32 i)
{
    return (Vert *)((__SIZE_TYPE__)tris + t * sizeof(Tri) + i * sizeof(Vert));
}

static inline void set_vert(Morph *self, s32 t, s32 i, s32 k)
{
    {
        Vert *v = vert_at(self->tris, t, i);
        v->x = lib_dptofp(D_006D42D0[k].x);
    }
    {
        Vert *v = vert_at(self->tris, t, i);
        v->y = lib_dptofp(D_006D42D0[k].y);
    }
}

void FUN_00329d50(Morph *self, s32 n, void *m, void *ctx)
{
    u8 c[16]; /* a, r, g, b das duas cores; só 8 bytes usados */
    Draw d;
    Draw *dp;
    s64 color;
    s32 i, j;
    u8 a, r, g, b;

    if (self->hasFill) {
        if (n == 3) {
            for (i = 0; i < 3; i++)
                set_vert(self, 0, i, i);
        } else if (n == 4) {
            for (i = 0; i < 3; i++) {
                set_vert(self, 0, i, i);
                set_vert(self, 1, i, i + 2);
            }
        } else {
            if (!FUN_003306b0(n, D_006D42D0))
                FUN_00330710(n, D_006D42D0, D_006D50D0);
            FUN_003446c0(n, D_006D42D0, D_006D4AD0);
            for (j = 0; j < n - 2; j++) {
                for (i = 0; i < 3; i++)
                    set_vert(self, j, i, D_006D4AD0[j].v[i]);
            }
        }
        FUN_0033f940(self->fill0, &c[0], &c[1], &c[2], &c[3]);
        FUN_0033f940(self->fill1, &c[4], &c[5], &c[6], &c[7]);
        {
            f32 fa = c[0] + self->ratio * (c[4] - c[0]);
            f32 fr = c[1] + self->ratio * (c[5] - c[1]);
            f32 fg = c[2] + self->ratio * (c[6] - c[2]);
            f32 fb = c[3] + self->ratio * (c[7] - c[3]);

            a = (s32)fa;
            r = (s32)fr;
            g = (s32)fg;
            b = (s32)fb;
            color = (a << 24) | (r << 16) | (g << 8) | b;
        }
        if (ctx) {
            FUN_003280d8(ctx, &color, 0);
            color = FUN_00327f90(ctx, color);
        }
        color = FUN_0033f980(color);
        d.p = D_003FAA68;
        dp = &d;
        flash_set_scissor(dp, self->clip, self->area);
        put_ad(&d, 3, 0);
        put_ad(&d, (s32)color, 1);
        FUN_00329810(m);
        {
            s32 k;

            for (j = 0; j < n - 2; j++) {
                for (k = 0; k < 3; k++)
                    put_xyz(&d, &vert_of(self->tris, j, k)->x);
            }
        }
        FUN_0033fbc0(dp, 0, self->clip);
    }
    if (self->hasLine) {
        FUN_0033f940(self->line0, &c[0], &c[1], &c[2], &c[3]);
        FUN_0033f940(self->line1, &c[4], &c[5], &c[6], &c[7]);
        {
            f32 fr = c[1] + self->ratio * (c[5] - c[1]);
            f32 fg = c[2] + self->ratio * (c[6] - c[2]);
            f32 fb = c[3] + self->ratio * (c[7] - c[3]);

            a = 0xFF;
            r = (s32)fr;
            g = (s32)fg;
            b = (s32)fb;
            color = (a << 24) | (r << 16) | (g << 8) | b;
        }
        if (ctx)
            color = FUN_00327f90(ctx, color);
    }
}
