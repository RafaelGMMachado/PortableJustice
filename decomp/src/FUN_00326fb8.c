/* Desenha um bitmap do Flash como um quadrilátero texturizado (pacote GIF). Nomes são hipóteses. */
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

static inline void put_rgbaq(Draw *d, u32 color, u32 q)
{
    ((u32 *)d->p)[0] = color;
    ((u32 *)d->p)[1] = q;
    ((u64 *)d->p)[1] = 1;
    d->p += 16;
}

static inline void put_xyz(Draw *d, f32 *v)
{
    s32 y = D_006D18B8.ty + (v[0] * D_006D18B8.m10 + v[1] * D_006D18B8.m11);
    s32 x = D_006D18B8.tx + (v[0] * D_006D18B8.m00 + v[1] * D_006D18B8.m01);

    put_ad(d, (u64)((x << 5) + 0x8000) | ((u64)((y << 4) + 0x8000) << 16) | ((u64)0xA000 << 20), 5);
}

typedef struct {
    char pad00[0x30];
    /* 0x30 */ f32 w;
    /* 0x34 */ f32 h;
    /* 0x38 */ s16 tw;
    /* 0x3A */ s16 th;
} Bitmap;

extern u8 *D_003FAA68;
extern u8 *D_003FAA64;
extern s32 D_003F7318;

extern s64 FUN_003280d8(void *ctx, s64 *color, s32 flag);

void FUN_00326fb8(Bitmap *self, Draw *d, void *ctx)
{
    f32 v[2];
    char pad[16]; /* sem uso; ocupa sp+16 no quadro do original */

    if (D_003F7318 - ((D_003FAA68 - D_003FAA64) >> 3) >= 3000) {
        put_ad(d, 0x61, 0x14);
        put_ad(d, (((s32)self->w << 14) | 5) | ((u64)(s32)self->h << 34), 8);
        if (ctx) {
            s64 color;

            put_ad(d, 0x15C, 0);
            color = 0x80808080;
            put_rgbaq(d, FUN_003280d8(ctx, &color, 0), 0);
        } else {
            put_ad(d, 0x114, 0);
            put_rgbaq(d, 0x80808080, 0);
        }
        put_ad(d, 0x100010, 3);
        v[0] = 0.0f;
        v[1] = 0.0f;
        put_xyz(d, v);
        put_ad(d, (self->th << 20) | 0x10, 3);
        v[0] = 0.0f;
        v[1] = self->h;
        put_xyz(d, v);
        put_ad(d, (self->tw << 4) | 0x100000, 3);
        v[1] = 0.0f;
        v[0] = self->w;
        put_xyz(d, v);
        put_ad(d, (self->tw << 4) | (self->th << 20), 3);
        v[0] = self->w;
        v[1] = self->h;
        put_xyz(d, v);
    }
}
