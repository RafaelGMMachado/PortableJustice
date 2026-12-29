/* FUN_001e7310: Power::EffectPolymorph, atualização por quadro: num quadro transforma a vítima, em outro acaba. Nomes são hipóteses. */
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
#ifdef __mips__
asm(".extern D_003F8A34, 4");
#endif

extern char *D_003F8A34;

extern Obj *handle_target(Handle *h);
extern char *FUN_001c0498(s32 bank);
extern void *lump_get_entry(char *pack, char *name, s32 load);
extern s32 FUN_001a43f8(void *sound, Obj *at, f32 volume);
extern s32 FUN_00120a70(Obj *victim, s32 end, f32 scale);

static inline void destroy(PolyCast *self)
{
    if (self) {
        VEnt *e = &self->vt[21];
        ((void (*)(void *, s32))e->f)((char *)self + e->d, 3);
    }
}

static inline void list_set14(Obj *l, f32 v)
{
    VEnt *e = &l->vt[14];
    ((void (*)(void *, f32))e->f)((char *)l + e->d, v);
}

s32 Power_EffectPolymorph_v2(PolyCast *self)
{
    self->age++;
    if (self->age == self->start) {
        void *sound = lump_get_entry(FUN_001c0498(6), D_003F8A34, 1);

        FUN_001a43f8(sound, handle_target(&self->caster), 1.0f);
        FUN_00120a70(self->victim, self->end, self->scale);
        list_set14(VC(Obj *, handle_target(&self->caster), 42), 1.0f);
    } else if (self->age == self->end) {
        destroy(self);
    }
    return 1;
}
