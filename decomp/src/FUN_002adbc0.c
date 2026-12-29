/* FUN_002adbc0: gerador periodico; quando visivel, sorteia uma direcao e lanca um objeto
 * (FUN_002ade80), em arco a partir do alto ou parado ao redor. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Obj {
    char *vt;
    s16 id;                 /* 0x04 */
    char p6[0x53];
    char name;              /* 0x59 */
    s8 falling;             /* 0x5A */
    s8 kind;                /* 0x5B */
    s32 period;             /* 0x5C */
    s32 count;              /* 0x60 */
    s32 f64;
    s32 f68;
} Obj;

typedef struct { s16 delta; s16 index; void *(*fn)(void *); } VPtr;
typedef struct { s16 delta; s16 index; s32 (*fn)(void *); } VInt;

extern struct { u32 seed; } D_003F727C;
extern s32 FUN_00162a20(V3 *, f32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void *FUN_0017b380(s32);
extern void Meteor_construct(void *, V3 *, s32, char *, V3 *, V3 *, s32, s32, s32);

static inline u32 rnd(void)
{
    D_003F727C.seed = D_003F727C.seed * 0x19660D + 0x3C6EF35F;
    return D_003F727C.seed >> 16;
}

static inline V3 *get_pos(Obj *o)
{
    VPtr *e = (VPtr *)(o->vt + 8);

    return (V3 *)e->fn((char *)o + e->delta);
}

static inline s32 get_heading(Obj *o)
{
    VInt *e = (VInt *)(o->vt + 0x18);

    return e->fn((char *)o + e->delta);
}

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z)
{
    r->x = x;
    r->y = y;
    r->z = z;
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3_mul(V3 *r, V3 *a, f32 s)
{
    v3_set(r, a->x * s, a->y * s, a->z * s);
}

void MeteorSpawner_v23(Obj *self)
{
    V3 pos;
    V3 dir;
    V3 target;
    V3 vel;
    V3 off;
    s16 ang;
    f32 sn;
    f32 cs;

    if (++self->count < self->period)
        return;
    self->count = 0;
    pos = *get_pos(self);
    if (!FUN_00162a20(&pos, 960.0f))
        return;
    ang = get_heading(self) + (rnd() % 10000 + 5000);
    sn = FUN_00142c98(ang);
    cs = FUN_00142d50(ang);
    v3_set(&dir, sn, cs, 0.0f);
    if (self->falling) {
        v3_set(&vel, dir.x * 575.0f, dir.y * 575.0f, dir.z);
        v3_add(&target, &pos, &vel);
        target.z += 575.0f;
        v3_set(&vel, (pos.x - target.x) / 60.0f, (pos.y - target.y) / 60.0f, -10.0f);
        Meteor_construct(FUN_0017b380(0xF8), &pos, self->id, &self->name, &target, &vel,
                     self->kind, self->f64, self->f68);
    } else {
        f32 r = (s32)(rnd() % 200) + 120.0f;

        v3_mul(&off, &dir, r);
        v3_add(&target, &pos, &off);
        target.z += -300.0f;
        Meteor_construct(FUN_0017b380(0xF8), &pos, self->id, &self->name, &target, 0,
                     self->kind, self->f64, self->f68);
    }
}
