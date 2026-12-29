#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 delta; s16 index; void *fn; } VE;
typedef struct Obj { char *vt; } Obj;

typedef struct Self {
    Obj *owner;         /* 0x0 */
} Self;

extern u32 D_003F7278;
extern char D_006C87B8[];
extern char D_004D5838[];

extern void particle_add(void *, V3 *, void *, f32);

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline f32 frand(void)
{
    return (f32)(s32)rnd() * 0.000015258789f;
}

static inline void v3set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void randdir(V3 *out)
{
    do {
        out->x = 2.0f * frand() - 1.0f;
        out->y = 2.0f * frand() - 1.0f;
        out->z = 2.0f * frand() - 1.0f;
    } while (out->x * out->x + out->y * out->y + out->z * out->z > 1.0f);
}

static inline void randvec(V3 *out)
{
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    randdir(out);
}

static inline void v3scale(V3 *out, V3 *a, f32 k)
{
    v3set(out, a->x * k, a->y * k, a->z * k);
}

static inline void v3sum(V3 *out, V3 *a, V3 *b)
{
    v3set(out, a->x + b->x, a->y + b->y, a->z + b->z);
}

/* Solta partículas em volta de `at` enquanto o tempo do dono não acaba. Nomes são hipóteses. */
void StickyLougieDebris_v3(Self *self, V3 *at)
{
    f32 left;
    s32 i;

    {
        VE *e = (VE *)(self->owner->vt + 0x78);
        left = ((f32 (*)(void *))e->fn)((char *)self->owner + e->delta) - 0.005f;
    }
    if (left > 0.0f) {
        V3 pos;
        V3 vel;
        V3 off;
        V3 t;

        {
            VE *e = (VE *)(self->owner->vt + 0x118);
            Obj *o = ((Obj *(*)(void *))e->fn)((char *)self->owner + e->delta);

            e = (VE *)(o->vt + 0x50);
            ((void (*)(void *, f32))e->fn)((char *)o + e->delta, -5.0f);
        }
        for (i = 0; i < 2; i++) {
            randvec(&t);
            off = t;
            v3scale(&vel, &off, 5.0f);
            v3sum(&pos, at, &vel);
            particle_add(D_006C87B8, &pos, D_004D5838, 0.0f);
        }
        {
            Obj *o = self->owner;
            VE *a = (VE *)(o->vt + 0x20);
            char *p = (char *)o + a->delta;
            VE *b = (VE *)(o->vt + 0x18);
            s32 n = ((s32 (*)(void *))b->fn)((char *)o + b->delta);

            ((void (*)(void *, s16))a->fn)(p, n + 0x5DC);
        }
    } else {
        left = 0.0f;
    }
    {
        VE *e = (VE *)(self->owner->vt + 0x80);
        ((void (*)(void *, f32))e->fn)((char *)self->owner + e->delta, left);
    }
}
