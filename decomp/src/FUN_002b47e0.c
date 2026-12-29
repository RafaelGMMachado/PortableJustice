/* FUN_002b47e0: na primeira vez troca a animacao; depois posiciona o efeito na borda do ator,
 * virado para ele, e o liga. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Obj { VE *vt; } Obj;

typedef struct Fx { void *p0; void *p4; void *p8; Obj *model; } Fx;

typedef struct Self {
    VE *vt;             /* 0x000 */
    s16 dir;            /* 0x004 */
    char p6[0x12];
    f32 w;              /* 0x018 */
    f32 h;              /* 0x01C */
    char p20[0xF8];
    Fx *fx;             /* 0x118 */
    char p11c[0x1D0];
    s32 started;        /* 0x2EC */
} Self;

typedef Obj *(*ObjFn)(void *);
typedef V3 *(*PosFn)(void *);
typedef f32 (*FltFn)(void *);
typedef void (*VecFn)(void *, V3 *);
typedef void (*IntFn)(void *, s32);

extern char D_003F99D0[];
extern const char D_003E5B68[];
extern const char D_003E5B80[];
extern const char D_003E5B98[];
extern void *lump_get_entry(void *, const char *, s32);
extern s32 FUN_00106a88(f32, void *, void *, s32);
extern void FUN_00106b78(void *, void *, s32);
extern f32 FUN_00142d50(s16);
extern f32 FUN_00142c98(s16);
extern short FUN_00142d70(f32, f32);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void FUN_0013f2a8(void *, const char *, f32);
extern void FUN_00174ae0(Fx *);

#define CALL(t, o, n) ((t)(o)->vt[n].f)((char *)(o) + (o)->vt[n].d)

static inline f32 fmax_s(f32 a, f32 b)
{
    f32 r;

#ifdef __mips__
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? b : a;
#endif
    return r;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_neg(V3 *r, V3 *a)
{
    v3_set(r, -a->x, -a->y, -a->z);
}

static inline void v3_mul(V3 *r, V3 *a, f32 s)
{
    v3_set(r, a->x * s, a->y * s, a->z * s);
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline Obj *slot36(Self *o) { return CALL(ObjFn, o, 36); }
static inline Obj *slot8(Obj *o) { return CALL(ObjFn, o, 8); }
static inline Obj *slot11(Obj *o) { return CALL(ObjFn, o, 11); }

void APCSpawnerCar_v2(Self *self)
{
    Obj *fx;
    V3 pos;
    V3 back;
    V3 side;
    V3 off;
    f32 radius;

    if (!self->started) {
        void *a;
        void *b;

        self->started = 1;
        a = lump_get_entry(D_003F99D0, D_003E5B68, 1);
        b = lump_get_entry(D_003F99D0, D_003E5B80, 1);
        FUN_00106a88(0.1f, slot11(slot8(slot36(self))), a, 0x802);
        FUN_00106b78(slot11(slot8(slot36(self))), b, 0x806);
    }
    fx = self->fx->model;
    pos = *CALL(PosFn, self, 1);
    radius = fmax_s(self->h, self->w) + 6.0f;
    pos.z += CALL(FltFn, self, 7) * 0.5f;
    {
        f32 x = FUN_00142d50(self->dir);
        f32 y = FUN_00142c98(self->dir);

        v3_set(&side, x, -y, 0.0f);
    }
    v3_neg(&back, &side);
    {
        VE *e = &fx->vt[2];
        void *o = (char *)fx + e->d;
        V3 *p = CALL(PosFn, self, 1);

        v3_mul(&off, &back, radius);
        v3_add(&side, p, &off);
        ((VecFn)e->f)(o, &side);
    }
    {
        VE *e = &fx->vt[4];
        void *o = (char *)fx + e->d;

        ((IntFn)e->f)(o, FUN_00142d70(back.y, back.x));
    }
    FUN_00188fd0(fx, actor_get_flags(fx) | 0x200);
    FUN_0013f2a8(fx, D_003E5B98, 0.06666667f);
    FUN_00174ae0(self->fx);
}
