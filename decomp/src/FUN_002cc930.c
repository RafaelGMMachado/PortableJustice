#include "../include/function_names.h"
#include "../include/common.h"

/* FUN_002cc930: construtor derivado de FUN_002c0190; cria o emissor abaixo do ponto. */

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Obj { VE *vt; } Obj;
typedef struct Handle { s32 p; } Handle;

typedef struct Emissor {
    VE *vt;                 /* 0x00 */
    char p4[8];
    f32 fC;                 /* 0x0C */
    u8 b10;                 /* 0x10 */
    u8 b11;                 /* 0x11 */
} Emissor;

typedef struct Parte {
    char p0[0x64];
} Parte;

typedef struct Comp {
    char p0[8];
    VE *vt;                 /* 0x08 */
} Comp;

typedef struct Self {
    char *vt;               /* 0x000 */
    char p4[0x34];
    V3 pos;                 /* 0x038 */
    char p44[0x444];
    s32 i488, i48C, i490;
    Emissor *em;            /* 0x494 */
    V3 v498[8];             /* 0x498 */
    s32 i4F8;
    Handle h4FC;            /* 0x4FC */
    Handle h500;            /* 0x500 */
    s32 i504;
    s32 i508;
    s32 i50C;
    s32 i510, i514, i518;
    s32 i51C, i520, i524, i528;
    s32 i52C, i530;
    f32 f534;
    s32 i538, i53C;
    s32 i540;
    f32 f544;
    s32 i548;
    f32 f54C;
    char *vt550;            /* 0x550 */
    s32 i554;
    s32 i558;
    s32 i55C;
    s64 marcas;             /* 0x560 */
    V3 v568;                /* 0x568 */
    V3 v574[8];             /* 0x574 */
    s32 i5D4, i5D8, i5DC, i5E0, i5E4, i5E8;
    Parte a5EC[2];          /* 0x5EC */
    Parte a6B4[4];          /* 0x6B4 */
    s32 i844, i848, i84C, i850;
} Self;

extern char D_003C3ED8[];
extern char D_003E7190[];
extern char D_003E71A0[];
extern char D_003E71B0[];
extern char D_003E71C0[];
extern char D_003E71D0[];
extern s32 D_003F9ADC;

extern void ScriptActor_construct(Self *, void *, V3 *, s16, s32);
extern void handle_set(Handle *, void *);
extern void FUN_0039ab58(Parte *);
extern void lump_get(char *);
extern void GameObject_v16(Self *, f32);
extern void *FUN_0017b380(s32);
extern Emissor *CylindricalForceField_construct(void *, V3 *);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void FUN_002a8560(Emissor *, s32);
extern void FUN_002cae10(Self *, char *);
extern void FUN_002cb5e0(Self *, f32);
extern void FUN_00181ce8(Self *);
extern s32 FUN_0013bc30(Self *, s32, s32, s32);
extern s32 EffectFireResistance_type(void);
extern Comp *EffectFireResistance_construct(void *, Self *);

#define THIS(o, n) ((char *)(o) + (o)->vt[n].d)

static inline void handle_init(Handle *h)
{
    h->p = 0;
    handle_set(h, 0);
}

static inline void v3_zera(V3 *v, s32 n)
{
    s32 i;

    for (i = n - 1; i != -1; i--, v++) {
        v->x = 0.0f;
        v->y = 0.0f;
        v->z = 0.0f;
    }
}

static inline void v3_zero(V3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static inline void partes_init(Parte *p, s32 n)
{
    s32 i;

    for (i = n - 1; i != -1; i--, p++)
        FUN_0039ab58(p);
}

static inline Obj *dono(Self *s)
{
    VE *e = (VE *)(s->vt + 0x150);

    return ((Obj *(*)(void *))e->f)((char *)s + e->d);
}

Self *boss_Brainiac_construct(Self *self, void *p2C, V3 *pos, s16 kind, s32 arg5)
{
    V3 p;
    V3 *pp = &p;
    Comp *c;

    p = *pos;
    ScriptActor_construct(self, p2C, &p, kind, arg5);
    self->vt = D_003C3ED8;
    v3_zera(self->v498, 8);
    handle_init(&self->h4FC);
    handle_init(&self->h500);
    self->vt550 = D_003E7190;
    v3_zero(&self->v568);
    v3_zera(self->v574, 8);
    partes_init(self->a5EC, 2);
    partes_init(self->a6B4, 4);
    c = 0;
    self->i5D8 = 23;
    self->i504 = 0;
    self->i50C = 0;
    self->i4F8 = 0;
    self->i510 = 0;
    self->i518 = 0;
    self->i514 = 0;
    self->i528 = 0;
    self->i524 = 0;
    self->i520 = 0;
    self->i51C = 0;
    self->i530 = 0;
    self->i5DC = 0x62;
    self->i52C = 0;
    self->i540 = 0;
    self->i554 = 0;
    self->i548 = 0;
    self->f544 = 50.0f;
    self->i5E8 = 0;
    self->f54C = 100.0f;
    self->i5D4 = 12;
    self->i558 = 1;
    self->i5E0 = 0x72;
    self->i53C = -1;
    self->i538 = -1;
    self->i5E4 = 0x37;
    lump_get(D_003E71A0);
    lump_get(D_003E71B0);
    lump_get(D_003E71C0);
    GameObject_v16(self, 1.4f);
    self->em = CylindricalForceField_construct(FUN_0017b380(0x98), pp);
    ((void (*)(void *, f32))self->em->vt[6].f)(THIS(self->em, 6), 110.0f);
    self->em->fC = 300.0f;
    self->em->b11 = 100;
    self->em->b10 = 110;
    ((void (*)(void *, s32))self->em->vt[12].f)(THIS(self->em, 12), 5);
    {
        V3 q = *((V3 *(*)(void *))self->em->vt[1].f)(THIS(self->em, 1));

        q.z -= 300.0f;
        ((void (*)(void *, V3 *))self->em->vt[2].f)(THIS(self->em, 2), &q);
    }
    FUN_00188fd0(self->em, actor_get_flags(self->em) | ((s64)0x9000 << 24));
    FUN_002a8560(self->em, 0);
    self->v568 = self->pos;
    FUN_002cae10(self, D_003E71D0);
    self->f534 = 48.0f;
    FUN_002cb5e0(self, 20.0f);
    self->i844 = self->i848 = -1;
    FUN_00181ce8(self);
    FUN_00188fd0(self, actor_get_flags(self) | 0x1000);
    self->marcas = actor_get_flags(self);
    self->i490 = 0;
    self->i488 = 0;
    self->i48C = 0;
    D_003F9ADC = 0;
    FUN_0013bc30(self, 0, 1, 1);
    {
        Obj *o = dono(self);
        VE *e = &o->vt[4];
        char *th = (char *)o + e->d;

        if (((s32 (*)(void *, s32))e->f)(th, EffectFireResistance_type()) == 0) {
            c = EffectFireResistance_construct(FUN_0017b380(12), self);
            o = dono(self);
            if (((s32 (*)(void *, Comp *))o->vt[2].f)(THIS(o, 2), c) != 0)
                goto fim;
        }
    }
    if (c != 0)
        ((void (*)(void *, s32))c->vt[21].f)(THIS(c, 21), 3);
fim:
    self->i84C = 0;
    self->i850 = 0;
    return self;
}
