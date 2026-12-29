/* FUN_001effd8: fabrica do efeito FUN_001ee5f8 (0x44 bytes): se a lista do ator ainda nao tem o item, cria e adiciona.
   Nomes sao hipoteses. */

#include "../include/function_names.h"
#include "../include/common.h"

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef void *(*PFP)(void *);

typedef struct Item {
    s32 f0;
    s32 f4;
    VE *vt;                 /* 0x08 */
} Item;

extern void *Power_EffectFlashEvade_type(void);

extern void *FUN_0017b380(s32);

extern Item *Power_EffectFlashEvade_construct(void *, void *, s32, s32, s32, f32);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

static inline void *o_150(void *o) { VE *e = VENT(o, 0x150); return ((PFP)e->f)((char *)o + e->d); }

static inline s32 list_add(void *l, Item *p)
{
    VE *e = VENT(l, 0x10);

    return ((s32 (*)(void *, Item *))e->f)((char *)l + e->d, p);
}

s32 FUN_001effd8(void *self, s32 a, s32 b, s32 c, f32 t)
{
    char *l = o_150(self);
    s32 r;

    {
        VE *e = VENT(l, 0x20);
        char *q = l + e->d;

        r = ((s32 (*)(void *, void *))e->f)(q, Power_EffectFlashEvade_type());
    }
    if (!r) {
        Item *p = Power_EffectFlashEvade_construct(FUN_0017b380(0x44), self, a, b, c, t);

        if (list_add(o_150(self), p))
            return 1;
        if (p)
            ((void (*)(void *, s32))p->vt[21].f)((char *)p + p->vt[21].d, 3);
    }
    return 0;
}
