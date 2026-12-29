#include "../include/function_names.h"
#include "../include/common.h"

/* Entra no estado 5 com a direção normalizada e a duração em quadros. Nomes são hipóteses. */
typedef struct { f32 x, y; } V2;
typedef struct {
    char p0[0x150];
    V2 dir;
    char p158[0x170 - 0x158];
    s32 f170;
    char p174[0x180 - 0x174];
    s32 state;
} Obj;
extern s32 lib_fixunssfsi(f32);

static inline f32 invsqrt(f32 x)
{
    u32 bits = *(u32 *)&x;
    s32 k = lib_fixunssfsi((f32)bits * -0.5f + 1.5973587e9f);

    return *(f32 *)&k;
}

static inline void v2_set(V2 *r, f32 x, f32 y)
{
    r->x = x;
    r->y = y;
}

static inline void v2_scale(V2 *v, f32 s)
{
    v2_set(v, v->x * s, v->y * s);
}

static inline f32 v2_len2(V2 *v)
{
    return v->x * v->x + v->y * v->y;
}

static inline V2 *v2_norm(V2 *v)
{
    V2 *w = v;

    v2_scale(w, invsqrt(v2_len2(v)));
    return v;
}

void StandardPlayerBot_v10(Obj *self, V2 *dir, f32 t)
{
    V2 d;

    self->state = 5;
    v2_set(&d, dir->x, dir->y);
    self->dir = d;
    d = *v2_norm(&self->dir);
    self->f170 = (s32)(t * 60.0f);
}
