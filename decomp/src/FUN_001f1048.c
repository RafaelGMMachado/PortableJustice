/* FUN_001f1048 (SpellTimestop): fabrica do efeito FUN_001f1168 (0xDC bytes): se a lista do ator ainda nao tem o item,
 * cria e poe na lista. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Item { s32 f0; s32 f4; VE *vt; } Item;
extern void *Power_EffectTimestop_type(void);
extern Item *Power_EffectTimestop_construct(void *, void *, s32, s32, f32);

extern void *FUN_0017b380(s32);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
static inline void *o_150(void *o) { VE *e = VENT(o, 0x150); return ((void * (*)(void *))e->f)((char *)o + e->d); }

static inline s32 list_add(void *l, Item *p) { VE *e = VENT(l, 0x10); return ((s32 (*)(void *, Item *))e->f)((char *)l + e->d, p); }

s32 FUN_001f1048(void *self, s32 a, s32 b, f32 t)
{
    Item *p = 0;
    void *l;
    s32 r;

    l = o_150(self);
    {
        VE *e = VENT(l, 0x20);
        char *o = (char *)l + e->d;

        r = ((s32 (*)(void *, void *))e->f)(o, Power_EffectTimestop_type());
    }
    if (!r) {
        p = Power_EffectTimestop_construct(FUN_0017b380(0xDC), self, a, b, t);
        if (list_add(o_150(self), p))
            return 1;
    }
    if (p != 0)
        ((void (*)(void *, s32))p->vt[21].f)((char *)p + p->vt[21].d, 3);
    return 0;
}
