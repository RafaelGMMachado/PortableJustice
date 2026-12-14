/* Escolhe qual dos dois alvos (+0x684 e +0x6BC) usar: 0 nenhum, 1 o primeiro, 2 o segundo. */
#include "../include/common.h"

typedef struct { f32 x, y, z; } Vec3;

typedef struct {
    s16 d;
    s16 i;
    void (*f)();
} VE;

typedef struct {
    VE *vtbl;
} Ent;

typedef struct {
    Ent ent;
    char pad004[0x3F0];
    /* 0x3F4 */ s32 f3F4;
    char pad3F8[0x28C];
    /* 0x684 */ char h1[0x38];
    /* 0x6BC */ char h2[4];
} Obj;

extern Ent *FUN_001da180(void *);
extern Ent *FUN_001dc660(void *);

static inline Vec3 *getpos(Ent *o)
{
    VE *e = &o->vtbl[1];
    return ((Vec3 *(*)(void *))e->f)((char *)o + e->d);
}

static inline void v3set(Vec3 *r, f32 x, f32 y, f32 z)
{
    r->x = x;
    r->y = y;
    r->z = z;
}

static inline void v3sub(Vec3 *r, Vec3 *a, Vec3 *b)
{
    v3set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline f32 len2(Vec3 *v)
{
    return v->x * v->x + v->y * v->y;
}

s32 FUN_001cca60(Obj *self)
{
    Ent *a;
    Ent *b;
    Vec3 t;
    Vec3 *p;
    f32 d1, d2;

    if (self->f3F4 != 0)
        return 0;
    a = FUN_001da180(self->h1);
    b = FUN_001dc660(self->h2);
    if (!a && !b)
        return 0;
    if (!b)
        return 1;
    if (!a)
        return 2;
    p = getpos(a);
    v3sub(&t, p, getpos(&self->ent));
    d1 = len2(&t);
    p = getpos(b);
    v3sub(&t, p, getpos(&self->ent));
    d2 = len2(&t);
    if (d1 <= d2)
        return 1;
    return 2;
}
