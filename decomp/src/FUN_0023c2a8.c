/* FUN_0023c2a8 (SpellSwordOfAtlantis): fim do golpe. Quando o tempo acaba, repõe o desenho do ator e encerra a
   habilidade; antes disso, faz o ator piscar trocando a máscara de peças visíveis. Nomes são hipóteses. */
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *(*f)(); } VE;
typedef struct Obj { VE *vt; } Obj;

typedef struct Sword {
    char p00[8];
    s32 level;              /* 0x08 */
    void *def;              /* 0x0C */
    Obj *o;                 /* 0x10 */
    char p14[4];
    s32 f18;                /* 0x18 */
    char p1C[0x10];
    VE *vt;                 /* 0x2C */
    s32 state;              /* 0x30 */
    s32 end;                /* 0x34 */
    s32 ev;                 /* 0x38 */
    s32 blink;              /* 0x3C */
    V3 a;                   /* 0x40 */
    V3 b;                   /* 0x4C */
    void *anim;             /* 0x58 */
} Sword;

typedef Obj *(*GetFn)(void *);
typedef void (*MaskFn)(void *, s32);
typedef void (*EndFn)(void *);

extern s32 D_003F736C;

static inline Obj *drawer(Obj *o)
{
    VE *e = &o->vt[39];

    return ((GetFn)e->f)((char *)o + e->d);
}

void FUN_0023c2a8(Sword *self)
{
    if (self->end - 1 < D_003F736C) {
        {
            Obj *d = drawer(self->o);
            VE *e = &d->vt[9];

            ((MaskFn)e->f)((char *)d + e->d, 0);
        }
        {
            VE *e = &self->vt[2];

            ((EndFn)e->f)((char *)self + e->d);
        }
    } else if (self->blink > 0) {
        Obj *d = drawer(self->o);
        VE *e = &d->vt[9];

        ((MaskFn)e->f)((char *)d + e->d, 1 << (--self->blink >> 1));
    }
}
