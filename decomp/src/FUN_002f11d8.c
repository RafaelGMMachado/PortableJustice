/* FUN_002f11d8: cria seis objetos em anel (raio 65) em volta do ator (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt {
    s16 delta;
    s16 pad;
    void *fn;
} VEnt;

typedef struct V3 {
    f32 x, y, z;
} V3;

typedef struct Obj {
    VEnt *vt;
    char pad4[0x3C];
    s64 f40;
} Obj;

typedef struct Sub {
    VEnt *vt;
} Sub;

typedef struct Self {
    char pad0[0x498];
    V3 pos;
} Self;

typedef struct Res {
    s8 hit;
    char pad[15];
} Res;

extern char D_003E89C0[];
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void FUN_00182c38(V3 *, V3 *, s32, s32, Res *, s32);
extern s32 FUN_00188c60(Self *);
extern Obj *FUN_001846f0(char *, V3 *, s16, s32);
extern s64 actor_get_flags(Obj *);
extern void FUN_00188fd0(Obj *, s64);
extern void FUN_001230f0(Obj *, f32, f32, s32, s32);

typedef void (*FloatFn)(void *, f32);
typedef Sub *(*GetFn)(void *);
typedef void (*IntFn)(void *, u32);

#define VE(o, off) ((VEnt *)((char *)(o)->vt + (off)))
#define THIS(o, off) ((char *)(o) + VE(o, off)->delta)

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_scale2(V3 *o, V3 *v, f32 k)
{
    v3_set(o, v->x * k, v->y * k, v->z);
}

static inline void v3_add(V3 *o, V3 *a, V3 *b)
{
    v3_set(o, a->x + b->x, a->y + b->y, a->z + b->z);
}

void FUN_002f11d8(Self *self)
{
    s32 ang;
    s32 i;

    ang = 0;
    for (i = 5; i >= 0; i--) {
        V3 dir;
        V3 pos;
        V3 off;
        Res res;
        f32 c;
        f32 s;
        Obj *o;

        c = FUN_00142c98(ang);
        s = FUN_00142d50(ang);
        ang += 0x2AAA;
        v3_set(&dir, c, s, 0.0f);
        v3_scale2(&off, &dir, 65.0f);
        v3_add(&pos, &self->pos, &off);
        FUN_00182c38(&off, &pos, 0x18, 0x18, &res, 0);
        pos = off;
        o = FUN_001846f0(D_003E89C0, &pos, FUN_00188c60(self), 0);
        if (o) {
            Sub *a;
            Sub *b;
            Sub *d;

            FUN_00188fd0(o, actor_get_flags(o) | ((s64)0x8000 << 28));
            ((FloatFn)VE(o, 0x80)->fn)(THIS(o, 0x80), 0.0f);
            a = ((GetFn)VE(o, 0x138)->fn)(THIS(o, 0x138));
            ((IntFn)VE(a, 0x58)->fn)(THIS(a, 0x58), 0x80C0C0C0);
            FUN_001230f0(o, 0.0f, 1.0f, 0xF, 0);
            d = ((GetFn)VE(o, 0x120)->fn)(THIS(o, 0x120));
            b = ((GetFn)VE(d, 0x68)->fn)(THIS(d, 0x68));
            ((IntFn)VE(b, 0x40)->fn)(THIS(b, 0x40), 0xFFFE);
            o->f40 = (o->f40 & 0xFF03FFFFFFFFFFFFLL) | ((s64)0x8000 << 39);
        }
    }
}
