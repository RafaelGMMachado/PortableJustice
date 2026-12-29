/* FUN_0028d8d0: efeito de impacto a frente de `pos`, na direcao `dir`; toca dois sons e
 * encerra o som anterior do objeto. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Obj {
    char pad0[0x18];
    s32 handle; /* 0x18 */
} Obj;

asm(".extern D_003F9814, 4");
asm(".extern D_003F9818, 4");
extern char *D_003F9814;
extern char *D_003F9818;
extern char D_003E4608[];

extern s32 lib_fixunssfsi(f32);
extern void FUN_00155c80(V3 *, f32, s32, s32, s32, s32);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a4640(void *, V3 *, f32);
extern void FUN_001a4038(s32);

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

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z)
{
    r->x = x;
    r->y = y;
    r->z = z;
}

static inline void v3_scale(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void v3_norm(V3 *out, V3 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
    *out = *v;
}

void ExplodingArrowEffect_v5(Obj *self, V3 *pos, V3 *dir)
{
    V3 n = *dir;
    V3 t;
    void *snd;

    v3_norm(&t, &n);
    v3_scale(&n, 24.0f);
    v3_set(&t, pos->x + n.x, pos->y + n.y, pos->z + n.z);
    FUN_00155c80(&t, 1.5f, 0, 0, 0, 0);
    snd = lump_get_entry(D_003E4608, D_003F9814, 1);
    t = *pos;
    FUN_001a4640(snd, &t, 1.0f);
    snd = lump_get_entry(D_003E4608, D_003F9818, 1);
    t = *pos;
    FUN_001a4640(snd, &t, 1.0f);
    FUN_001a4038(self->handle);
    self->handle = -1;
}
