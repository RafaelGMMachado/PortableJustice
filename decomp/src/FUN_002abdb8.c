#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt { s16 d; s16 pad; void *f; } VEnt;
typedef struct { VEnt *vt; } Base;
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; } Obj;
typedef struct { f32 x, y, z; } V3;
typedef struct { Obj *p; } Handle;

typedef struct Self {
    VEnt *vt;
    u8 pad4[0xD4];
    Handle h;
} Self;

typedef void *(*GetFn)(void *);
typedef s32 (*TestFn)(void *);
typedef void (*ColorFn)(void *, s32);
typedef f32 (*FloatFn)(void *);

extern s32 D_003F786C;
extern u8 D_006CB148[];

extern void Swingable_v24(Self *);
extern Base *handle_target(Handle *);
extern V3 FUN_00188d68(Self *);
extern void particle_add(void *, V3 *, V3 *, f32);
extern void FUN_002ac030(Self *);

#define VENT(o, off) ((VEnt *)((char *)(o)->vt + (off)))
#define SELFP(o, e) ((char *)(o) + (e)->d)

static inline void *vget(Base *o, s32 off)
{
    VEnt *e = VENT(o, off);
    return ((GetFn)e->f)(SELFP(o, e));
}

static inline s32 has_fc(Obj *o)
{
    return o && o->fC;
}

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z)
{
    r->x = x;
    r->y = y;
    r->z = z;
}

static inline void v3_scale(V3 *r, V3 *a, f32 s)
{
    v3_set(r, a->x * s, a->y * s, a->z * s);
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

/* Efeito: tinge o alvo do handle e solta 10 particulas com vetores sorteados (nomes sao hipoteses). */
void TorcheLamp_v24(Self *self)
{
    s32 i;

    Handle *h;

    Swingable_v24(self);
    if (D_003F786C)
        return;
    h = &self->h;
    if (has_fc(h->p)) {
        V3 pos, b, a;
        VEnt *e;

        {
            Base *o = vget(handle_target(h), 0x138);

            e = VENT(o, 0x58);
            ((ColorFn)e->f)(SELFP(o, e), 0x806060);
        }
        pos = *(V3 *)vget(handle_target(h), 0x8);
        e = VENT(self, 0x38);
        pos.z += ((FloatFn)e->f)(SELFP(self, e)) + 5.0f;
        for (i = 9; i >= 0; i--) {
            {
                V3 r = FUN_00188d68(self);
                v3_scale(&a, &r, 5.0f);
            }
            v3_add(&b, &pos, &a);
            {
                V3 r = FUN_00188d68(self);
                v3_scale(&a, &r, 6.0f);
            }
            particle_add(D_006CB148, &b, &a, 0.0f);
        }
        {
            Base *c = vget((Base *)self, 0x130);

            e = VENT(c, 0x50);
            if (((TestFn)e->f)(SELFP(c, e)))
                FUN_002ac030(self);
        }
    }
}
