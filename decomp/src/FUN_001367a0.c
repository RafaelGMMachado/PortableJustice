/* Fabrica: cria o item de cor (FUN_001368f8, 0x44 bytes) e o poe na lista do ator, se ainda
 * nao houver um. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V { s16 d; s16 i; void *f; } V;
typedef struct O { V *vt; } O;

extern void *FUN_0017b380(s32);
extern void *EffectProjectileSwoosh_type(void);
#ifdef __mips__
extern void *EffectProjectileSwoosh_construct(void *, O *, s32, s32, s32, f32, s32, s32, s32, s32, f32, f32);
#define ITEM_NEW(p, o, a, b, c, x, d, e, g, h, y, z) FUN_001368f8(p, o, a, b, c, x, d, e, g, h, y, z)
#else
extern void *EffectProjectileSwoosh_construct(void *, O *, f32, s32, f32, f32, s32, s32, s32, s32, s32, void *);
#define ITEM_NEW(p, o, a, b, c, x, d, e, g, h, y, z) \
    FUN_001368f8(p, o, x, a, y, z, b, c, d, e, g, (void *)(__PTRDIFF_TYPE__)(h))
#endif

static inline O *items(O *o)
{
    V *v = &o->vt[42];
    return ((O *(*)(void *))v->f)((char *)o + v->d);
}

/* No EABI do EE inteiros e floats usam registradores separados: a ordem abaixo so muda a alocacao.
 * Fora do EE vale a ordem dos chamadores e da definicao de FUN_001368f8 ja no repositorio. */
#ifdef __mips__
s32 FUN_001367a0(O *o, s32 a, s32 b, s32 c, f32 x, s32 d, s32 e, s32 g, s32 h, f32 y, f32 z)
#else
s32 FUN_001367a0(O *o, s32 a, s32 b, s32 c, s32 d, s32 e, s32 g, s32 h, f32 x, f32 y, f32 z)
#endif
{
    O *p = items(o);
    V *v = &p->vt[4];
    char *q = (char *)p + v->d;

    if (((s32 (*)(void *, void *))v->f)(q, EffectProjectileSwoosh_type()) != 0)
        return 0;
    {
        void *s = ITEM_NEW(FUN_0017b380(0x44), o, a, b, c, x, d, e, g, h, y, z);
        O *l = items(o);
        V *w = &l->vt[2];

        ((s32 (*)(void *, void *))w->f)((char *)l + w->d, s);
        return 1;
    }
}
