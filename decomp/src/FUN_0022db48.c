/* FUN_0022db48 (BarrierWall): desenha o contorno da parede com quatro linhas: base, topo e os dois lados.
   Nomes sao hipoteses. */
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 delta; s16 index; void *fn; } VE;

typedef struct Obj {
    VE *vt;                 /* 0x00 */
    s16 yaw;                /* 0x04 */
} Obj;

typedef struct Wall {
    VE *vt;                 /* 0x00 */
    s16 yaw;                /* 0x04 */
    f32 radius;             /* 0x08 */
    f32 height;             /* 0x0C */
    char p10[8];
    f32 hx, hy;             /* 0x18 */
    char p20[0x48];
    s32 start;              /* 0x68 */
    s32 time;               /* 0x6C */
    f32 health;             /* 0x70 */
    V3 normal;              /* 0x74 */
    s32 player;             /* 0x80 */
} Wall;

extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
#ifdef __mips__
extern void FUN_0018c398(V3 *, V3 *, s32, s32, s32, s32, s32, s32, s32, s32, f32);
#else
extern void FUN_0018c398(V3 *, V3 *, f32, s32, s32, s32, s32, s32, s32, s32, s32);
#endif

static inline V3 *vpos(void *p)
{
    Obj *o = p;
    VE *e = &o->vt[1];
    return ((V3 *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline f32 vraio(void *p)
{
    Obj *o = p;
    VE *e = &o->vt[5];
    return ((f32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline f32 valtura(void *p)
{
    Obj *o = p;
    VE *e = &o->vt[7];
    return ((f32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

void FUN_0022db48(Wall *self)
{
    V3 dir;
    V3 base;
    V3 a;
    V3 b;
    V3 c;
    V3 a2;
    V3 e;
    V3 b2;

    {
        f32 k = FUN_00142c98(self->yaw);

        v3_set(&dir, k, FUN_00142d50(self->yaw), 0.0f);
    }
    base = *vpos(self);
    {
        f32 k = vraio(self);

        c = dir;
        v3_mul(&b, &c, k);
        v3_add(&a, &base, &b);
    }
    {
        f32 k = vraio(self);

        e = dir;
        v3_mul(&a2, &e, k);
        v3_sub(&b, &base, &a2);
    }
#ifdef __mips__
    FUN_0018c398(&a, &b, 0, 0xFF, 0, 0x37, 0, 0xFF, 0, 0x37, 0.0f);
#else
    FUN_0018c398(&a, &b, 0.0f, 0, 0xFF, 0, 0x37, 0, 0xFF, 0, 0x37);
#endif
    a2 = a;
    b2 = b;
    a.z += valtura(self);
    b.z += valtura(self);
#ifdef __mips__
    FUN_0018c398(&a, &b, 0, 0xFF, 0, 0x80, 0, 0xFF, 0, 0x80, 0.0f);
#else
    FUN_0018c398(&a, &b, 0.0f, 0, 0xFF, 0, 0x80, 0, 0xFF, 0, 0x80);
#endif
#ifdef __mips__
    FUN_0018c398(&a, &a2, 0, 0xFF, 0, 0x80, 0, 0xFF, 0, 0x80, 0.0f);
#else
    FUN_0018c398(&a, &a2, 0.0f, 0, 0xFF, 0, 0x80, 0, 0xFF, 0, 0x80);
#endif
#ifdef __mips__
    FUN_0018c398(&b, &b2, 0, 0xFF, 0, 0x80, 0, 0xFF, 0, 0x80, 0.0f);
#else
    FUN_0018c398(&b, &b2, 0.0f, 0, 0xFF, 0, 0x80, 0, 0xFF, 0, 0x80);
#endif
}
