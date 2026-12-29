/* FUN_002cb9c8: empurra os jogadores dentro do alcance para longe do objeto (direcao sorteada
 * se as posicoes coincidem no plano). Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; void *(*fn)(void *); } VEnt;
typedef struct Ctrl { char *vt; } Ctrl;
typedef struct Player {
    char pad0[0x6C];
    void *actor;
    Ctrl *ctrl;
    char pad74[0x44];
} Player;

extern Player D_006C2D60[];
extern struct { u32 seed; } D_003F7278;
extern s32 FUN_001ccca8(s32);
extern f32 FUN_002ca018(void *, s32);
extern s32 lib_fixunssfsi(f32);

static inline V3 *pos_of(void *o)
{
    VEnt *e = (VEnt *)(*(char **)o + 8);

    return (V3 *)e->fn((char *)o + e->delta);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void sub3(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline u32 rnd(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}

static inline f32 frand(void)
{
    return (f32)(s32)rnd() * 0.000015258789f;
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

void FUN_002cb9c8(void *self, f32 range, f32 force)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        if (FUN_001ccca8(i)) {
            Player *p = &D_006C2D60[i];

            if (p->actor) {
                Ctrl *c = p->ctrl;

                if (FUN_002ca018(self, i) < range) {
                    V3 *me = pos_of(self);
                    V3 d;
                    VEnt *e;

                    sub3(&d, pos_of(p->actor), me);
                    if (d.x * d.x + d.y * d.y == 0.0f) {
                        V3 n;
                        V3 t;

                        V3 *q = &t;
                        f32 k;

                        t.x = 2.0f * frand() - 1.0f;
                        t.y = 2.0f * frand() - 1.0f;
                        t.z = 2.0f * frand() - 1.0f;
                        k = invsqrt(t.x * t.x + t.y * t.y + t.z * t.z);
                        v3_scale(q, k);
                        n = *q;
                        d = n;
                        d.z = 0.0f;
                    }
                    e = (VEnt *)(c->vt + 0x50);
                    ((void (*)(void *, V3 *, f32))e->fn)((char *)c + e->delta, &d, force);
                }
            }
        }
    }
}
