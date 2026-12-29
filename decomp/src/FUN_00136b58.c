/* FUN_00136b58: desenha um rastro perpendicular ao movimento do ator, com largura propria ou do ator.
 * Nomes e layout sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Actor {
    VE *vt;
    char p4[0xC];
    u8 size;                /* 0x10 */
} Actor;

typedef struct Handle {
    void *p;
} Handle;

typedef struct Obj {
    s32 x0;
    Handle h;               /* 0x04 */
    char p8[8];
    s32 trail;              /* 0x10 */
    char p14[8];
    f32 alpha;              /* 0x1C */
    f32 width;              /* 0x20 */
} Obj;

typedef Actor *(*ObjFn)(void *);
typedef void (*VelFn)(V3 *, void *);
typedef V3 *(*PosFn)(void *);

extern Actor *handle_target(Handle *h);
extern u32 lib_fixunssfsi(f32 v);
extern void FUN_0018e058(s32 trail, V3 *a, V3 *b, f32 alpha);

#define VENT(o, n) (&(o)->vt[n])
#define THIS(o, e) ((char *)(o) + (e)->d)

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline f32 rsqrt_approx(f32 v) {
    union {
        f32 f;
        u32 i;
    } u;

    u.f = v;
    u.i = lib_fixunssfsi((f32)u.i * -0.5f + 1.5973587e9f);
    return u.f;
}

static inline V3 normalize(V3 *v) {
    f32 k = rsqrt_approx(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_set(v, v->x * k, v->y * k, v->z * k);
    return *v;
}

static inline V3 *pos_of(Handle *h) {
    Actor *a = handle_target(h);
    VE *e = VENT(a, 1);
    return ((PosFn)e->f)(THIS(a, e));
}

void FUN_00136b58(Obj *self) {
    V3 side;
    V3 dir;
    f32 w;
    f32 width = self->width;
    Handle *h;
    V3 *pd;

    if (width < 0.0f)
        w = handle_target(&self->h)->size;
    else
        w = width;
    h = &self->h;
    pd = &dir;
    ((s32 *)&side)[0] = 0;
    ((s32 *)&side)[1] = 0;
    ((s32 *)&side)[2] = 0;
    {
        Actor *a = handle_target(h);
        VE *e = VENT(a, 35);
        Actor *body = ((ObjFn)e->f)(THIS(a, e));
        VE *g = VENT(body, 5);

        ((VelFn)g->f)(pd, THIS(body, g));
    }
    {
        V3 n = normalize(&dir);
    }
    side.z = 0.0f;
    v3_set(&side, dir.y * w, -dir.x * w, w * side.z);
    {
        V3 a;
        V3 b;
        V3 *p = pos_of(h);

        pd = &a;
        v3_set(&a, p->x - side.x, p->y - side.y, p->z - side.z);
        p = pos_of(h);
        v3_set(&b, p->x + side.x, p->y + side.y, p->z + side.z);
        FUN_0018e058(self->trail, pd, &b, self->alpha);
    }
}
