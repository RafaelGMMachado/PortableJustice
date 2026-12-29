#include "../include/function_names.h"
#include "../include/common.h"

/* Devolve o ponto de mira de um ator: soquete da arma, ou um ponto a frente dele, encostado no alvo. */

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;

extern void *lib_dynamic_cast(void *, void *, s32, void *, void *, void *);
extern void Creature_type(void);
extern void GameObject_type(void);
extern s32 FUN_00276e50(void *, s32, s32);
extern void FUN_0017e2c0(void *, V3 *, s32, void *, s32, V3 *, s32, f32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern f32 sqrtf(f32);

static inline void *dcast(Obj *p)
{
    VEnt *vt;

    if (!p)
        return 0;
    vt = p->vt;
    return lib_dynamic_cast(vt->fn, (void *)Creature_type, 1, (char *)p + vt->delta, (void *)GameObject_type, p);
}

static inline void *vptr(Obj *o, s32 n)
{
    VEnt *e = &o->vt[n];

    return ((void *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline s32 vint(Obj *o, s32 n)
{
    VEnt *e = &o->vt[n];

    return ((s32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline f32 vfloat(Obj *o, s32 n)
{
    VEnt *e = &o->vt[n];

    return ((f32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline void v3_sub(V3 *r, const V3 *a, const V3 *b)
{
    r->x = a->x - b->x;
    r->y = a->y - b->y;
    r->z = a->z - b->z;
}

static inline f32 v3_dot(const V3 *a, const V3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void v3_scale(V3 *r, V3 v, f32 s)
{
    r->x = v.x * s;
    r->y = v.y * s;
    r->z = v.z * s;
}

static inline V3 v3_subr(const V3 *a, const V3 *b)
{
    V3 r;

    r.x = a->x - b->x;
    r.y = a->y - b->y;
    r.z = a->z - b->z;
    return r;
}

static inline f32 v3_len(const V3 *a)
{
    return sqrtf(a->x * a->x + a->y * a->y + a->z * a->z);
}

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z)
{
    r->x = x;
    r->y = y;
    r->z = z;
}

static inline void v3_sub2(V3 *r, const V3 *a, const V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline f32 v3_dotv(V3 a)
{
    return a.x * a.x + a.y * a.y + a.z * a.z;
}

static inline void v3_add(V3 *a, const V3 *b)
{
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

V3 FUN_00124568(Obj *self, Obj *target, s32 slot)
{
    V3 r;
    void *chr;

    r.x = 0.0f;
    r.y = 0.0f;
    r.z = 0.0f;
    chr = dcast(self);
    if (chr != 0 && slot != 0) {
        s32 bone = FUN_00276e50(chr, 0, slot);

        if (bone < 0)
            return r;
        {
            void *mesh = vptr(vptr(self, 39), 2);
            V3 pos = *(V3 *)vptr(self, 1);
            s32 dir = vint(self, 3);
            void *info = vptr(vptr(vptr(self, 36), 8), 11);

            FUN_0017e2c0(mesh, &pos, dir, info, bone, &r, 0, 1.0f);
        }
    } else {
        r = *(V3 *)vptr(self, 1);
        {
            f32 radius = vfloat(self, 5);

            r.x += radius * FUN_00142c98(vint(self, 3));
        }
        {
            f32 radius = vfloat(self, 5);

            r.y += radius * FUN_00142d50(vint(self, 3));
        }
        r.z += vfloat(self, 7) * 0.5f;
        if (target != 0) {
            V3 d;
            V3 t;
            f32 len;

            v3_sub2(&d, vptr(target, 1), &r);
            len = sqrtf(v3_dot(&d, &d));
            {
                f32 k = (len - vfloat(target, 5)) / len;

                v3_scale(&t, d, k);
            }
            v3_add(&r, &t);
        }
    }
    return r;
}
