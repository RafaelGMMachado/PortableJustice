/* FUN_001cb380: arremessa o objeto que o personagem segura, como projetil, na
 * direcao do angulo dele (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VEnt {
    s16 delta;
    s16 pad;
    void *fn;
} VEnt;

typedef struct Obj {
    VEnt *vt;
} Obj;

typedef struct Rtti {
    s16 off;
    s16 pad;
    void *ti;
} Rtti;

typedef struct Thing {
    Rtti *rtti;          /* 0x00 */
    char p4[0x28];
    s32 owner;           /* 0x2C */
} Thing;

typedef struct Shot {
    VEnt *vt;
    char p4[0x28];
    s32 owner;           /* 0x2C */
    char p30[0xC4];
    f32 vx;              /* 0xF4 */
    f32 vy;              /* 0xF8 */
    char pFC[0xA0];
    s32 p19c;            /* 0x19C */
} Shot;

typedef struct Self {
    VEnt *vt;
    s16 angle;           /* 0x04 */
    char p6[0x362];
    s32 player;          /* 0x368 */
} Self;

typedef struct Player {
    s32 state;
    char p4[0xB4];
} Player;

typedef struct Mtx { f32 m[12]; } Mtx;
typedef struct Handle { s32 v[3]; } Handle;

extern Player D_006C2D60[];

extern s32 FUN_001ca4f0(Self *);
extern void FUN_0017e2c0(void *, V3 *, void *, void *, s32, V3 *, s32, f32);
extern f32 FUN_00142c98(s16);
extern f32 FUN_00142d50(s16);
extern s32 lib_fixunssfsi(f32);
extern void *handle_target(void *);
extern void handle_set(s32 *, void *);
extern void lib_memset(void *, s32, s32);
extern void FUN_00259510(void *, Mtx *);
extern void Swingable_type(void);
extern void GameObject_type(void);
extern Thing *lib_dynamic_cast(void *, void (*)(void), s32, void *, void (*)(void), void *);
extern void *FUN_0017b380(s32);
extern Shot *PhProp_construct_0029e5e0(void *, V3 *, f32, Mtx *, void *, void *, void *, u32);
extern void FUN_0029e7b0(Shot *, s32);
extern void FUN_00182110(Thing *);
extern void FUN_001ca648(Self *);
extern void FUN_001cc6b8(Self *);
extern s32 FUN_00167d10(void);
extern void list_free_all(s32 *);

static inline Obj *vobj(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return ((Obj *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline s32 vint(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return ((s32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline f32 vfloat(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return ((f32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 invsqrt(f32 x)
{
    union {
        f32 f;
        u32 u;
        s32 s;
    } in, out;

    in.f = x;
    out.s = lib_fixunssfsi((f32)in.u * -0.5f + 1.5973587e9f);
    return out.f;
}

static inline void v3_scale(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void v3_copy(V3 *d, const V3 *a)
{
    *d = *a;
}

static inline void mtx_clear(Mtx *m)
{
    lib_memset(m, 0, sizeof(Mtx));
}

static inline void h_zero(Handle *h)
{
    h->v[0] = 0;
}

static inline void h_set(Handle *h, void *src)
{
    handle_set(h->v, src);
}

static inline void *h_get(Handle *h)
{
    return handle_target(h->v);
}

static inline void h_drop(Handle *h)
{
    list_free_all(h->v);
}

static inline Thing *as_thing(Thing *o)
{
    if (!o)
        return 0;
    return lib_dynamic_cast(o->rtti->ti, Swingable_type, 1, (char *)o + o->rtti->off, GameObject_type, o);
}

#define SET_FLAGS(self, mask)                                                  \
    {                                                                          \
        Obj *o_ = vobj(self, 39);                                              \
        VEnt *e_ = &o_->vt[9];                                                 \
                                                                               \
        ((void (*)(void *, s32))e_->fn)((char *)o_ + e_->delta,                \
                                        vint(vobj(self, 39), 8) & (mask));     \
    }

void FUN_001cb380(Self *self)
{
    V3 pos;
    V3 dir;
    Handle held;
    Mtx m;

    if (FUN_001ca4f0(self) != 5)
        return;
    v3_set(&pos, 0.0f, 0.0f, 0.0f);
    {
        void *a = vobj(vobj(self, 39), 2);
        void *b;
        void *c;

        dir = *(V3 *)vobj(self, 1);
        b = vobj(self, 3);
        c = vobj(vobj(vobj(self, 36), 8), 11);
        FUN_0017e2c0(a, &dir, b, c, 0, &pos, 0, vfloat(self, 15));
    }
    {
        f32 x = FUN_00142c98(self->angle);
        f32 s;

        v3_set(&dir, x, FUN_00142d50(self->angle), 0.0f);
        s = invsqrt(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
        v3_scale(&dir, s);
        /* O original copia a direção para o espaço que depois é do handle; a cópia
         * não é lida, mas está no código. */
        v3_copy((V3 *)&held, &dir);
        dir.z += 0.35f;
        v3_scale(&dir, 525.0f);
    }
    {
        void *src = vobj(vobj(self, 37), 3);

        h_zero(&held);
        h_set(&held, handle_target(src));
    }
    mtx_clear(&m);
    FUN_00259510(h_get(&held), &m);
    if (*(s32 *)vobj(vobj(self, 37), 3)) {
        Thing *t = as_thing(handle_target(vobj(vobj(self, 37), 3)));

        if (t) {
            Mtx tm;
            void *mem;
            V3 p;
            void *a;
            void *b;
            void *c;
            Shot *shot;

            mtx_clear(&tm);
            FUN_00259510(t, &tm);
            mem = FUN_0017b380(0x248);
            p = *(V3 *)vobj(t, 1);
            a = vobj(vobj(t, 39), 2);
            b = vobj(vobj(t, 39), 4);
            c = vobj(vobj(t, 39), 6);
            shot = PhProp_construct_0029e5e0(mem, &p, 1.0f, &tm, a, b, c, 0x108100);
            shot->vx = dir.x;
            shot->vy = dir.y;
            {
                Obj *o = vobj(shot, 35);
                VEnt *e = &o->vt[6];

                ((void (*)(void *, Shot *, V3 *))e->fn)((char *)o + e->delta, shot, &dir);
            }
            FUN_0029e7b0(shot, 0x80000);
            shot->p19c = 0;
            shot->owner = t->owner;
            FUN_00182110(t);
        }
    }
    {
        Obj *o = vobj(self, 37);
        VEnt *e = &o->vt[5];

        ((void (*)(void *, Self *))e->fn)((char *)o + e->delta, self);
    }
    FUN_001ca648(self);
    FUN_001cc6b8(self);
    {
        s32 st = D_006C2D60[self->player].state;

        if (st == 9) {
            SET_FLAGS(self, ~2)
        } else if (st == 11 || st == 12) {
            SET_FLAGS(self, ~1)
        } else if (st == 3) {
            if (FUN_00167d10() == 11)
                SET_FLAGS(self, ~1)
        }
    }
    h_drop(&held);
}
