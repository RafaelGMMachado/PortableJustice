/* FUN_00123e70 (metodo do personagem): cria um EffectPowSprite e o poe na lista de efeitos; se a lista recusar,
   destroi o efeito. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Actor { VE *vt; } Actor;
typedef struct PowSprite { s32 f0, f4; VE *vt; } PowSprite;

extern void *FUN_0017b380(s32);
extern PowSprite *EffectPowSprite_construct(void *, Actor *, s32, BYREF(V3), s32, f32, f32, f32, s32, s32, u32, u32);

s32 FUN_00123e70(Actor *o, s32 tex, BYREF_PARAM(V3, pos), s32 life, f32 size0, f32 size1, f32 size2, s32 angle0, s32 angle1,
                 u32 color0, u32 color1)
{ BYREF_LOCAL(V3, pos)
    PowSprite *s = EffectPowSprite_construct(FUN_0017b380(0x40), o, tex, BYREF_ARG(pos), life, size0, size1, size2, angle0, angle1, color0, color1);
    VE *e = &o->vt[42];
    Actor *list = ((Actor *(*)(void *))e->f)((char *)o + e->d);
    VE *a = &list->vt[2];

    if (((s32 (*)(void *, PowSprite *))a->f)((char *)list + a->d, s))
        return 1;
    if (s) {
        VE *d = &s->vt[21];

        ((void (*)(void *, s32))d->f)((char *)s + d->d, 3);
    }
    return 0;
}
