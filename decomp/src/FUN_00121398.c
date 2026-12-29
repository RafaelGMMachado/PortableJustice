/* FUN_00121398: EffectPolymorph: guarda a pose do alvo, carrega o modelo novo e ajusta tamanho e opacidade. Nomes são hipóteses. */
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

extern char D_003CABB8[];

extern Obj *handle_target(Handle *h);
extern void *FUN_0019d0c0(void *dst, void *src);
extern void FUN_00258300(Obj *o);
extern void FUN_002564f0(Obj *o, char *name);
extern void FUN_002559c0(Obj *o, char *name);
extern void FUN_002561a0(Obj *o, char *name);

static inline void vsetf(Obj *o, s32 n, f32 v)
{
    VEnt *e = &o->vt[n];
    ((void (*)(void *, f32))e->f)((char *)o + e->d, v);
}

static inline void pose_copy(Pose *d, Pose *s)
{
    FUN_0019d0c0(d, s);
    d->anim = s->anim;
    d->f12 = 0;
}

void FUN_00121398(Polymorph *self)
{
    Handle *h = &self->target;
    f32 a, b;

    pose_copy(&self->pose, VC(Pose *, VC(Obj *, VC(Obj *, handle_target(h), 36), 9), 5));
    VC(void, VC(Obj *, handle_target(h), 39), 1);
    FUN_00258300(handle_target(h));
    VC(void, VC(Obj *, handle_target(h), 40), 1);
    FUN_002564f0(handle_target(h), D_003CABB8);
    FUN_002559c0(handle_target(h), D_003CABB8);
    FUN_002561a0(handle_target(h), D_003CABB8);
    a = VC(f32, VC(Obj *, handle_target(h), 41), 11);
    b = VC(f32, VC(Obj *, handle_target(h), 41), 9);
    vsetf(VC(Obj *, handle_target(h), 41), 10, a * self->scale);
    vsetf(VC(Obj *, handle_target(h), 41), 8, b * self->scale);
    vsetf(handle_target(h), 16, 1.0f);
}
