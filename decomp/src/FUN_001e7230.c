/* FUN_001e7230: construtor de Power::EffectPolymorph. Nomes são hipóteses. */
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

extern VEnt D_003B8A58[];

/* O 2º argumento segue no registrador para o construtor da base. */
extern PolyCast *Effect_construct(PolyCast *self, void *caster);

PolyCast *Power_EffectPolymorph_construct(PolyCast *self, void *victim, s32 start, s32 length, f32 scale)
{
    Effect_construct(self, victim);
    self->vt = D_003B8A58;
    self->victim = victim;
    self->end = start + length;
    self->scale = scale;
    self->start = start;
    self->age = 0;
    return self;
}
