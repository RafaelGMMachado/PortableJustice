/* FUN_00265638: atualiza um efeito preso a um objeto (raio variavel) e as faiscas (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Handle { void *p; } Handle;

typedef struct Slot {
    s32 p0[2];
    u8 f8;                      /* 0x8 */
    char p9;
    s16 s0, s1, s2, s3;         /* 0xA */
    s16 t0, t1, t2, t3;         /* 0x12 */
    char p1A[2];
    f32 w0;                     /* 0x1C */
    f32 w1;                     /* 0x20 */
    f32 w2;                     /* 0x24 */
    f32 w3;                     /* 0x28 */
    f32 f2c;                    /* 0x2C */
    V3 pos;                     /* 0x30 */
} Slot;                         /* 0x3C */

typedef struct Self {
    s32 p0;
    Handle h;                   /* 0x04 */
    char p8[8];
    s32 light;                  /* 0x10 */
    s32 sparks;                 /* 0x14 */
    Slot slot;                  /* 0x18 */
    s32 timer;                  /* 0x54 */
    s32 sign;                   /* 0x58 */
    s32 lo;                     /* 0x5C */
    s32 hi;                     /* 0x60 */
    s32 mode;                   /* 0x64 */
    s32 period;                 /* 0x68 */
    s16 c0, c1, c2, c3;         /* 0x6C */
    s16 r, g, b, a;             /* 0x74 */
    s32 base;                   /* 0x7C */
    s32 shift;                  /* 0x80 */
    s32 size;                   /* 0x84 */
    char p88[4];
    s8 bone;                    /* 0x8C */
} Self;

extern s32 D_003F736C;
extern s32 D_003FAC0C;
extern struct { u32 seed; } D_003F7278;

extern void *handle_target(Handle *h);
extern void FUN_00259670(void *obj, s32 bone, V3 *out);
extern void FUN_00173128(Slot *);
extern f32 FUN_00143e48(s32);
extern void face_sprite_add(V3 *, f32, f32, s32, s32, s32, s32, s32, s32, s32);

static inline u32 rnd16(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void EffectLightHalo_v1(Self *self)
{
    V3 pos;

    v3_set(&pos, 0.0f, 0.0f, 0.0f);
    FUN_00259670(handle_target(&self->h), self->bone, &pos);
    if (self->light) {
        s32 mode = self->mode;
        f32 t = self->slot.w0;

        switch (mode) {
        case 0:
            t = (f32)self->lo;
            break;
        case 1:
            if (D_003F736C > self->timer) {
                self->timer = D_003F736C + self->period;
                {
                    f32 rf = (f32)(s32)rnd16() * 0.000015258789f;
                    t = (f32)self->lo + (f32)(self->hi - self->lo) * rf;
                }
            }
            break;
        case 2:
            if (D_003F736C > self->timer) {
                self->sign = -self->sign;
                self->timer = D_003F736C + self->period;
                if (self->sign == 1)
                    t = (f32)self->lo;
                else
                    t = (f32)self->hi;
            }
            if (self->period != 0)
                t += (f32)self->sign * (f32)(self->hi - self->lo) / (f32)self->period;
            break;
        case 3:
            if (D_003F736C > self->timer) {
                self->timer = D_003F736C + self->period;
                if (t == (f32)self->lo)
                    t = (f32)self->hi;
                else
                    t = (f32)self->lo;
            }
            break;
        }
        if (t >= 300.0f)
            t = 299.0f;
        if (t < 0.0f)
            t = 0.0f;
        {
            Slot *slot;
            f32 g;
            V3 tmp;
            s16 a1, a2, a3, a4;

            tmp = pos;
            a1 = self->c0;
            a2 = self->c1;
            a3 = self->c2;
            a4 = self->c3;
            g = 1.0f / (t * t);
            slot = &self->slot;
//B
            slot->pos = tmp;
            slot->w2 = t;
            slot->w1 = g;
            slot->w3 = g;
            slot->s0 = a1;
            slot->f2c = 0.0f;
            slot->t0 = a1;
            slot->s1 = a2;
            slot->t1 = a2;
            slot->s2 = a3;
            slot->t2 = a3;
            slot->s3 = a4;
            slot->t3 = a4;
            slot->w0 = t;
            slot->f8 = 0;
//E
            FUN_00173128(slot);
        }
    }
    if (self->sparks != 0) {
        f32 r = FUN_00143e48(D_003F736C * 16 + ((s32)(__SIZE_TYPE__)self + 5) * 0x19660D);
        face_sprite_add(&pos, (f32)self->size, (f32)(self->base + ((s32)(r * 22.0f) << self->shift)), self->r, self->g, self->b, self->a, D_003FAC0C, 0, 2);
    }
}
