/* FUN_00120a70: cria o EffectPolymorph num ator e o põe na lista de efeitos dele. Devolve 1 se pegou. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

/* Entrada de vtable do g++ 2.95. */
typedef struct VEnt {
    s16 d;
    s16 i;
    void *f;
} VEnt;
/* Objeto polimórfico com a vtable em +0 (ator, modelo, lista de efeitos). */
typedef struct Obj {
    VEnt *vt;
} Obj;
typedef struct Handle {
    Obj *p;
} Handle;
/* Pose guardada do modelo. */
typedef struct Pose {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 anim; /* 0x0C */
    s16 f10;
    s16 f12;  /* 0x12 */
} Pose;
/* EffectPolymorph: troca o modelo do alvo por outro, menor. */
typedef struct Polymorph {
    s32 f0;
    Handle target; /* 0x04 */
    VEnt *vt;      /* 0x08 */
    s32 f0C[4];
    Pose pose;     /* 0x1C */
    s32 f30[3];
    f32 scale;     /* 0x3C */
} Polymorph;
/* Power::EffectPolymorph: conjuração, com o efeito num quadro e o fim em outro. */
typedef struct PolyCast {
    s32 f0;
    Handle caster; /* 0x04 */
    VEnt *vt;      /* 0x08 */
    Obj *victim;   /* 0x0C */
    s32 age;       /* 0x10 */
    s32 start;     /* 0x14 */
    s32 end;       /* 0x18 */
    f32 scale;     /* 0x1C */
} PolyCast;

#define VC(R, o, n) \
    ({ Obj *o_ = (Obj *)(o); ((R (*)(void *))o_->vt[n].f)((char *)o_ + o_->vt[n].d); })

extern s64 actor_get_flags(void *o);
extern void *EffectBunny_type(void);
extern void *EffectSteadyParticleStream_type(void);
extern void *FUN_0017b380(s32 size);
extern Polymorph *EffectBunny_construct(void *mem, Obj *target, s32 time, f32 scale);
extern s32 FUN_0013f630(Obj *o, s32 n);
extern void FUN_00121398(Polymorph *self);

#define EFFECTS(o) VC(Obj *, o, 42)

/* Efeito da lista com o tipo dado, ou nulo. */
#define FIND(o, KEY)                                                      \
    ({                                                                    \
        Obj *l_ = EFFECTS(o);                                             \
        VEnt *e_ = &l_->vt[4];                                            \
        char *p_ = (char *)l_ + e_->d;                                    \
        ((Polymorph *(*)(void *, void *))e_->f)(p_, KEY());               \
    })

static inline s32 list_add(Obj *l, Polymorph *p)
{
    VEnt *e = &l->vt[2];
    return ((s32 (*)(void *, Polymorph *))e->f)((char *)l + e->d, p);
}

static inline void destroy(Polymorph *self)
{
    if (self) {
        VEnt *e = &self->vt[21];
        ((void (*)(void *, s32))e->f)((char *)self + e->d, 3);
    }
}

s32 FUN_00120a70(Obj *target, s32 time, f32 scale)
{
    Polymorph *p;

    if (actor_get_flags(target) & 0x800000) {
        return 0;
    }
    if (actor_get_flags(target) & ((s64)0x8000 << 23)) {
        return 0;
    }
    p = 0;
    if (!FIND(target, EffectBunny_type)) {
        destroy(FIND(target, EffectSteadyParticleStream_type));
        p = EffectBunny_construct(FUN_0017b380(sizeof(Polymorph)), target, time, scale);
        if (list_add(EFFECTS(target), p)) {
            FUN_0013f630(target, 2);
            FUN_00121398(p);
            return 1;
        }
    }
    destroy(p);
    return 0;
}
