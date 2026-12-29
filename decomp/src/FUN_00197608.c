#include "../include/function_names.h"
#include "../include/common.h"

/* FUN_00197608: estado 4, guarda a direcao 2D normalizada (padrao (0,1)) e zera o vetor dos elementos. */

typedef struct { f32 x, y; } V2;
typedef struct { f32 x, y, z; } V3;
typedef struct {
    char p0[0xC];
    V3 v;               /* 0x0C */
} Elem;                 /* 0x18 */
typedef struct {
    s32 count;          /* 0x00 */
    char p4[0x10];
    Elem *elems;        /* 0x14 */
    char p18[0xC];
    s32 state;          /* 0x24 */
    char p28[0x34];
    f32 f5C;
    s32 i60;
    V2 dir;             /* 0x64 */
} Obj;

extern s32 lib_fixunssfsi(f32);

static inline f32 fmax_s(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a > b ? a : b;
#endif
    return r;
}
static inline s32 *imax(s32 *a, s32 *b)
{
    return *a < *b ? b : a;
}
static inline f32 invsqrt(f32 x)
{
    u32 bits = *(u32 *)&x;
    s32 k = lib_fixunssfsi((f32)bits * -0.5f + 1.5973587e9f);

    return *(f32 *)&k;
}
static inline void v2_scale(V2 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
}
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void FUN_00197608(Obj *self, s32 n, V2 *dir, f32 t)
{
    union { V2 d; V3 v; } u;
    s32 one;
    s32 i;

    self->state = 4;
    self->f5C = fmax_s(1.0f, t);
    one = 1;
    self->i60 = *imax(&one, &n);
    if (__builtin_fabsf(dir->x * dir->x + dir->y * dir->y) > 0.0001f) {
        V2 t = *dir;
        v2_scale(&t, invsqrt(t.x * t.x + t.y * t.y));
        u.d = t;
        self->dir = u.d;
    } else {
        u.d.x = 0.0f;
        u.d.y = 1.0f;
        self->dir = u.d;
    }
    for (i = 0; i < self->count; i++) {
        v3_set(&u.v, 0.0f, 0.0f, 0.0f);
        self->elems[i].v = u.v;
    }
}
