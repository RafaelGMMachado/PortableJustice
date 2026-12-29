/* FUN_001bdac8: atualiza o efeito (luz pulsante) de um objeto e o grava no slot que FUN_001bd9e8 escolheu */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Data {
    char p0[0x10];
    u16 a;          /* 0x10 */
    u16 b;          /* 0x12 */
    u16 mode;       /* 0x14 */
    u16 period;     /* 0x16 */
    s16 c0, c1, c2, c3; /* 0x18 */
    u16 base;       /* 0x20 */
    u8 sh;          /* 0x22 */
    u8 r, g, bl, al; /* 0x23 */
    s8 sparks;      /* 0x27 */
    u8 sz;          /* 0x28 */
} Data;

typedef struct Obj {
    Data *d;        /* 0x0 */
    u32 flags;      /* 0x4: bit 31 = alternancia do modo 2 */
    char p8[0x18];
    s32 timer;      /* 0x20 */
    char p24[4];
    s32 x, y, z;    /* 0x28 */
} Obj;

typedef struct Slot {
    s32 p0[2];
    u8 f8;          /* 0x8 */
    char p9;
    s16 s0, s1, s2, s3; /* 0xA */
    s16 t0, t1, t2, t3; /* 0x12 */
    char p1A[2];
    f32 w0;         /* 0x1C */
    f32 w1;         /* 0x20 */
    f32 w2;         /* 0x24 */
    f32 w3;         /* 0x28 */
    s32 f2c;        /* 0x2C */
    V3 pos;         /* 0x30 */
    char p3C[8];
} Slot;             /* 0x44 */

extern Slot D_006BD318[];
extern s32 D_003F736C;
extern struct { u32 seed; } D_003F7278;

static inline u32 rnd16(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}
extern s32 D_003FB198;

extern u32 FUN_001bd9e8(Obj *);
extern void FUN_00173128(Slot *);
extern f32 FUN_00143e48(s32);
/* A definição recebe a V3 primeiro e por valor. No EE isso dá os mesmos registradores (a struct vai como ponteiro); no
 * i386 não. O tremor do brilho sai do endereço da vaga: fora do EE, vale o endereço que ela tem no console. */
#ifdef __mips__
extern void face_sprite_add(f32, f32, V3 *, s32, s32, s32, s32, s32, s32, s32);
#define SPARK(pos, size, scale, ...) FUN_0018c218(size, scale, &(pos), __VA_ARGS__)
#define SLOT_ADDRESS(slot, idx) ((s32)(s64)(slot))
#define INV_SQUARE(f) (1.0f / ((f) * (f)))
#else
extern void face_sprite_add(BYREF(V3), f32, f32, s32, s32, s32, s32, s32, s16, s32);
#define SPARK(pos, size, scale, ...) FUN_0018c218(BYREF_ARG(pos), size, scale, __VA_ARGS__)
#define SLOT_ADDRESS(slot, idx) ((s32)(0x006BD318 + (idx) * sizeof(Slot)))
/* 1/0 no EE dá o maior float, não infinito. */
#define INV_SQUARE(f) ((f) != 0.0f ? 1.0f / ((f) * (f)) : 3.4028235e38f)
#endif

void world_light_update(Obj *self)
{
    Data *d = self->d;
    V3 pos;
    u32 idx;
    Slot *slot;
    s32 t;
    s32 mode;

    pos.x = (f32)self->x * 0.25f;
    pos.y = (f32)self->y * 0.25f;
    pos.z = (f32)self->z * 0.25f;
    idx = FUN_001bd9e8(self);
    if (idx < 0x10) {
        mode = d->mode;
        slot = &D_006BD318[idx];
        t = (s32)slot->w0;
        switch (mode) {
        case 0:
            t = d->a;
            break;
        case 1:
            if (D_003F736C > self->timer) {
                self->timer = D_003F736C + d->period;
                {
                    f32 rf = (f32)(s32)rnd16() * 0.000015258789f;
                    t = d->a + (s32)((f32)(s32)(d->b - d->a) * rf);
                }
            }
            break;
        case 2:
            if (D_003F736C > self->timer) {
                self->timer = D_003F736C + d->period;
                if (self->flags & 0x80000000) {
                    t = d->a;
                    self->flags &= 0x7FFFFFFF;
                } else {
                    t = d->b;
                    self->flags |= 0x80000000;
                }
            }
            if (d->period != 0) {
                s32 sg = 1;
                if (self->flags & 0x80000000)
                    sg = -1;
                t += sg * (d->b - d->a) / d->period;
            }
            break;
        case 3:
            if (D_003F736C > self->timer) {
                self->timer = D_003F736C + d->period;
                if (t != d->a)
                    t = d->a;
                else
                    t = d->b;
            }
            break;
        case 4:
            break;
        }
        if (d->mode != 4) {
            f32 f, g;
            V3 tmp;
            s16 a1, a2, a3, a4;
            if (t >= 0x12C)
                t = 0x12B;
            if (t < 0)
                t = 0;
            f = (f32)t;
            tmp = pos;
            a1 = d->c0;
            a2 = d->c1;
            a3 = d->c2;
            a4 = d->c3;
            g = INV_SQUARE(f);
            slot->pos = tmp;
            slot->w1 = g;
            slot->w2 = f;
            slot->f2c = 0;
            slot->s0 = a1;
            slot->s1 = a2;
            slot->s2 = a3;
            slot->t0 = a1;
            slot->t1 = a2;
            slot->w3 = g;
            slot->t2 = a3;
            slot->s3 = a4;
            slot->t3 = a4;
            slot->w0 = f;
            slot->f8 = 0;
            FUN_00173128(slot);
        }
        if (d->sparks != 0 && D_003FB198 != 0) {
            f32 r = FUN_00143e48(D_003F736C * 16 + (SLOT_ADDRESS(slot, idx) + 5) * 0x19660D);
            SPARK(pos, (f32)d->sz, (f32)(d->base + ((s32)(r * 22.0f) << d->sh)), d->r, d->g, d->bl, d->al, D_003FB198, 0, 2);
        }
    }
}
