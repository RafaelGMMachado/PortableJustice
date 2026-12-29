/* FUN_001d12f0: passo de um golpe: traca um segmento a frente do ator (estocada que vai e volta,
 * ou varredura em arco) e encerra ao acertar. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat33 { f32 m[9]; } Mat33;

typedef struct Actor {
    char *vt;
    s16 heading;            /* 0x04 */
} Actor;

typedef struct Self {
    Actor *actor;
    s32 f4;
    s32 end;                /* 0x08 */
    char pC[0x18];
    s32 thrust;             /* 0x24 */
    s32 clockwise;          /* 0x28 */
    char p2C[0x1A];
    s8 active;              /* 0x46 */
    s8 p47;
    s32 length;             /* 0x48 */
} Self;

typedef struct { s16 delta; s16 index; void *(*fn)(void *); } VPtr;
typedef struct { s16 delta; s16 index; f32 (*fn)(void *); } VFlt;

extern struct { s32 v; } D_003F736C;
extern s32 FUN_001ca4f0(Actor *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void lib_memset(void *, s32, s32);
extern void FUN_00140f80(Mat33 *);
extern void FUN_001417d8(Mat33 *, s32, s32);
extern void FUN_001424a8(V3 *, Mat33 *, V3 *);
extern f32 FUN_001cc7b0(Actor *);
extern s32 FUN_00188228(V3 *, V3 *, s32, s32, s32, f32);
extern void FUN_001ca728(Actor *);

static inline V3 *pos_of(Actor *o)
{
    VPtr *e = (VPtr *)(o->vt + 8);

    return (V3 *)e->fn((char *)o + e->delta);
}

static inline f32 height_of(Actor *o)
{
    VFlt *e = (VFlt *)(o->vt + 0x38);

    return e->fn((char *)o + e->delta);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_scale(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void v3_mul(V3 *r, V3 *a, f32 s)
{
    v3_set(r, a->x * s, a->y * s, a->z * s);
}

static inline void mat_zero(Mat33 *m)
{
    lib_memset(m, 0, sizeof(Mat33));
}

void FUN_001d12f0(Self *self)
{
    V3 dir;
    V3 pos;
    Mat33 m;

    if (FUN_001ca4f0(self->actor) == 1) {
        Actor *a = self->actor;
        s32 elapsed = D_003F736C.v - (self->end - self->length);
        f32 sn = FUN_00142c98(a->heading);
        f32 cs = FUN_00142d50(a->heading);

        v3_set(&dir, sn, cs, 0.0f);
        pos = *pos_of(self->actor);
        pos.z += height_of(self->actor) * 0.5f;
        mat_zero(&m);
        FUN_00140f80(&m);
        if (self->thrust) {
            f32 t = 2.0f * ((f32)elapsed / (f32)self->length);

            if (t > 1.0f)
                t = 2.0f - t;
            v3_scale(&dir, (FUN_001cc7b0(self->actor) + 6.0f) * t);
        } else {
            Mat33 rot;
            Mat33 *r;
            V3 out;
            V3 reach;
            s16 ang = (s32)(2.0f * ((f32)elapsed / (f32)self->length - 0.5f) * 60.0f * 182.04445f);

            if (!self->clockwise)
                ang = -ang;
            mat_zero(&rot);
            r = &rot;
            FUN_00140f80(r);
            FUN_001417d8(r, 2, ang);
            v3_set(&out, 0.0f, 0.0f, 0.0f);
            FUN_001424a8(&out, r, &dir);
            v3_mul(&reach, &out, FUN_001cc7b0(self->actor) + 6.0f);
            dir = reach;
        }
        if (FUN_00188228(&pos, &dir, 7, 0, 0, 1.0f)) {
            FUN_001ca728(self->actor);
            self->active = 0;
        }
    }
}
