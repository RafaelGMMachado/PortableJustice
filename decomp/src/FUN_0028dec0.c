/* FUN_0028dec0: emissor preso a um dono; depois de um tempo sorteado lanca um
 * projetil numa direcao aleatoria e, se ligado, solta 5 faiscas (nomes sao hipoteses). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Obj { VE *vt; } Obj;
typedef struct Owner { VE *vt; char p4[0xB0]; s16 time; } Owner;
typedef struct Self {
    Owner *owner;
    f32 *speed;
    char p8[0xC];
    V3 offset;
    f32 spread;
    s32 sparks;
    s32 done;
} Self;

extern struct { u32 seed; } D_003F7278;
extern char D_006BC800[];
extern char D_006C97E0[];

extern void FUN_00142640(V3 *out, void *table, V3 *pos);
extern u32 lib_fixunssfsi(f32);
extern void particle_add(char *, V3 *, V3 *, f32);

#define VENT(o, n) (&((Obj *)(o))->vt[n])

static inline u32 rnd(void) {
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}

static inline f32 frand(void) {
    return (f32)(s32)rnd() * 0.000015258789f;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_scale(V3 *r, const V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_add(V3 *v, const V3 *a) { v->x += a->x; v->y += a->y; v->z += a->z; }
static inline void v3_sub(V3 *r, const V3 *a, const V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

static inline void randdir(V3 *out) {
    out->x = 2.0f * frand() - 1.0f;
    out->y = 2.0f * frand() - 1.0f;
    out->z = 2.0f * frand() - 1.0f;
}

static inline void randvec(V3 *out) {
    v3_set(out, 0.0f, 0.0f, 0.0f);
    do {
        randdir(out);
    } while (out->x * out->x + out->y * out->y + out->z * out->z > 1.0f);
}

static inline f32 inv_sqrt(f32 x)
{
    union { f32 f; u32 u; } c;

    c.f = x;
    c.u = lib_fixunssfsi(1597358720.0f + (f32)c.u * -0.5f);
    return c.f;
}

static inline V3 v3_normalize(V3 *v)
{
    v3_scale(v, v, inv_sqrt(v->x * v->x + v->y * v->y + v->z * v->z));
    return *v;
}

void RainingArrowEffect_v3(Self *self, V3 *pos)
{
    V3 hit, target, dir, r;
    s32 n;
    Owner *owner;

    v3_set(&hit, 0.0f, 0.0f, 0.0f);
    FUN_00142640(&hit, D_006BC800, pos);
    owner = self->owner;
    n = 240 - (s32)(frand() * 20.0f);
    if (self->done == 0 && owner->time < n) {
        f32 k = self->spread * frand();
        V3 *p = &r;

        randdir(&r);
        v3_scale(p, p, inv_sqrt(r.x * r.x + r.y * r.y + r.z * r.z));
        dir = *p;
        v3_set(&target, dir.x * k, dir.y * k, 0.0f);
        v3_add(&target, &self->offset);
        v3_sub(&dir, &target, pos);
        {
        V3 *q;
        V3 unused = v3_normalize(&dir);

        q = &dir;
        v3_scale(&dir, &dir, *self->speed);
        {
            void *o;
            VE *e = VENT(self->owner, 35);

            o = ((void *(*)(void *))e->f)((char *)self->owner + e->d);
            e = VENT(o, 6);
            ((void (*)(void *, Owner *, V3 *))e->f)((char *)o + e->d, self->owner, q);
        }
        self->done = 1;
        }
    }
    if (self->sparks) {
        s32 i;

        for (i = 0; i < 5; i++) {
            randvec(&r);
            dir = r;
            v3_scale(&target, &dir, 10.0f);
            particle_add(D_006C97E0, pos, &target, 0.0f);
        }
    }
}
