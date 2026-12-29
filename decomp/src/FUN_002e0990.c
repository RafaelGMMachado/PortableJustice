/* FUN_002e0990: onda de choque que empurra o alvo global e os dois heróis próximos.
 * Nomes e layout são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003FBC64, 16");

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Actor {
    VE *vt;
} Actor;

typedef struct Self {
    VE *vt;                 /* 0x000 */
    char p4[0x180];
    s32 spare;              /* 0x184 */
    char p188[8];
    s32 muted;              /* 0x190 */
} Self;

typedef struct Info {
    char p0[0x6C];
    Actor *actor;           /* 0x06C */
    char p70[0x48];
} Info;

typedef struct List { Actor *a[3]; } List;

typedef V3 *(*PosFn)(void *);

extern Info D_006C2D60[];
extern Actor *D_003F9AB0;
extern f32 D_003FBC64;
extern f32 D_003FBC6C;

extern s64 actor_get_flags(void *);
extern s32 lib_fixunssfsi(f32);
extern f32 sqrtf(f32);
extern void FUN_00186828(Actor *, V3 *, s32, s32, s32, s32);

static inline V3 *get_pos(void *o)
{
    VE *e = &((Actor *)o)->vt[1];

    return ((PosFn)e->f)((char *)o + e->d);
}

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

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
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

static inline List make_list(Actor *a, Actor *b, Actor *c)
{
    List r;

    r.a[0] = a;
    r.a[1] = b;
    r.a[2] = c;
    return r;
}

void FUN_002e0990(Self *self)
{
    List list;
    s32 i;

    list = make_list(D_003F9AB0, D_006C2D60[0].actor, D_006C2D60[1].actor);
    i = 0;
    /* laco em goto: o for sofre reducao de forca (o jogo refaz o indice); o do vazio alinha o rotulo */
    do {
    } while (0);
loop:
    {
        Actor *a = list.a[i];

        if (a && !(actor_get_flags(a) & 0x800000) && !(a == D_003F9AB0 && self->spare)) {
            V3 *p = get_pos(self);
            V3 *q = get_pos(a);
            V3 d;
            f32 len;
            f32 power;

            v3_set(&d, p->x - q->x, p->y - q->y, p->z - q->z);
            len = sqrtf(d.x * d.x + d.y * d.y);
            if (len < D_003FBC64) {
                V3 t;

                power = 100.0f;
                if (a == D_003F9AB0)
                    power = 15.0f;
                else if (D_003FBC6C < len)
                    power = (1.0f - (len - D_003FBC6C) / (D_003FBC64 - D_003FBC6C)) * power;
                if (self->muted)
                    power = 0.0f;
                v3_norm(&t, &d);
                v3_scale(&d, power);
                FUN_00186828(a, &d, 0, 0, 0, 0);
            }
        }
        i++;
        if (i < 3)
            goto loop;
    }
}
