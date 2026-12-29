/* FUN_0027c528: atualiza a matriz de desenho de um projetil, orientada pela velocidade (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
typedef struct { f32 m[12]; } Mtx;
typedef struct Obj Obj;
typedef struct { s16 delta; s16 pad; void *(*fn)(void *); } VFn;
typedef struct { s16 delta; s16 pad; f32 (*fn)(void *); } VFlt;
typedef struct { s16 delta; s16 pad; void (*fn)(Mtx *, void *); } VMtx;
typedef struct { s16 delta; s16 pad; void (*fn)(void *, V3 *, Mtx *); } VPut;
struct Obj { char *vt; };
typedef struct { char pad0[0x10]; char *vt; } Model;

typedef struct {
    char *vt;
    char pad4[0x58 - 4];
    Model *model;               /* 0x58 */
    char pad5C[4];
    char vel[0xA8 - 0x60];
    char anim[0xB8 - 0xA8];
    f32 scale;                  /* 0xB8 */
    char padBC[0xC8 - 0xBC];
    s32 moving;                 /* 0xC8 */
} Self;

extern void StandardEffects_v7(void *);
extern void lib_memset(void *, s32, s32);
extern void FUN_00259510(Self *, Mtx *);
extern void FUN_00140fb0(Mtx *);
extern void FUN_00142388(Mtx *, f32, f32, f32);
extern void FUN_00141618(Mtx *, Mtx *, Mtx *);
extern void FUN_00256c10(Self *, Mtx *, s32, s32);
extern void StandardExternalForce_v5(V3 *, void *);
extern void FUN_00143180(Mtx *, V3 *, V3 *, f32);

extern u32 lib_fixunssfsi(f32); /* float -> u32 */

static inline void mat_clear(Mtx *m) { lib_memset(m, 0, 0x30); }
static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3_scale(V3 *r, f32 k) { r->x *= k; r->y *= k; r->z *= k; }
static inline void v3_neg(V3 *r, V3 *a) { v3_set(r, -a->x, -a->y, -a->z); }
static inline V3 *pos(void *o) { VFn *e = (VFn *)(*(char **)o + 8); return (V3 *)e->fn((char *)o + e->delta); }
static inline f32 rsqrt(f32 v)
{
    union { f32 f; u32 u; } r;

    r.f = v;
    r.u = lib_fixunssfsi((f32)r.u * -0.5f + 1.5973587e9f);
    return r.f;
}

static inline void v3_copy(V3 *d, V3 *s) { *d = *s; }
void ActorProjectile_v24(Self *self)
{
    Mtx m;

    StandardEffects_v7(self->anim);
    if (self->moving == 0) {
        if (self->scale == 1.0f) {
            FUN_00256c10(self, 0, 1, 1);
        } else {
            Mtx s;

            mat_clear(&m);
            FUN_00259510(self, &m);
            mat_clear(&s);
            FUN_00140fb0(&s);
            FUN_00142388(&s, 1.0f, self->scale, self->scale);
            FUN_00141618(&m, &s, &m);
            FUN_00256c10(self, &m, 1, 1);
        }
    } else {
        V3 v, p, n;
        Mtx s;
        VFlt *e;

        mat_clear(&m);
        StandardExternalForce_v5(&v, self->vel);
        v3_scale(&v, rsqrt(v.x * v.x + v.y * v.y + v.z * v.z));
        v3_copy(&p, &v);
        v3_copy(&p, pos(self));
        v3_neg(&n, &v);
        e = (VFlt *)(self->vt + 0x78);
        FUN_00143180(&m, &p, &n, e->fn((char *)self + e->delta));
        mat_clear(&s);
        FUN_00140fb0(&s);
        FUN_00142388(&s, 1.0f, self->scale, self->scale);
        FUN_00141618(&m, &s, &m);
        FUN_00256c10(self, &m, 1, 1);
    }
    {
        Model *model = self->model;
        VPut *put = (VPut *)(model->vt + 0x20);
        void *target = (char *)model + put->delta;
        V3 *at = pos(self);
        VFn *g = (VFn *)(self->vt + 0x118);
        Obj *o = (Obj *)g->fn((char *)self + g->delta);
        VMtx *h = (VMtx *)(o->vt + 0x28);

        h->fn(&m, (char *)o + h->delta);
        put->fn(target, at, &m);
    }
}
