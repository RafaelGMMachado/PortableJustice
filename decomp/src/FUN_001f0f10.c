/* FUN_001f0f10 (SpellHeal): fabrica do efeito FUN_001f00f8 (0xC0 bytes): tira da lista do ator o item que ja houver,
 * cria outro e poe na lista. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Item { s32 f0; s32 f4; VE *vt; } Item;
extern void *Power_EffectHeal_type(void);
#ifdef __mips__
extern Item *Power_EffectHeal_construct(void *, void *, f32, s32, s32, void *);
#else
extern Item *Power_EffectHeal_construct(void *, void *, s32, s32, void *, f32);
#endif

extern void *FUN_0017b380(s32);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
static inline void *o_150(void *o) { VE *e = VENT(o, 0x150); return ((void * (*)(void *))e->f)((char *)o + e->d); }

static inline s32 list_add(void *l, Item *p) { VE *e = VENT(l, 0x10); return ((s32 (*)(void *, Item *))e->f)((char *)l + e->d, p); }
static inline void item_delete(Item *p) { if (p) ((void (*)(void *, s32))p->vt[21].f)((char *)p + p->vt[21].d, 3); }

s32 FUN_001f0f10(void *self, f32 t, s32 a, s32 b, void *c)
{
    void *l = o_150(self);
    Item *p;

    {
        VE *e = VENT(l, 0x20);
        char *o = (char *)l + e->d;

        p = ((Item *(*)(void *, void *))e->f)(o, Power_EffectHeal_type());
    }
    item_delete(p);
    {
#ifdef __mips__
        Item *q = Power_EffectHeal_construct(FUN_0017b380(0xC0), self, t, a, b, c);
#else
        Item *q = Power_EffectHeal_construct(FUN_0017b380(0xC0), self, a, b, c, t);
#endif

        if (list_add(o_150(self), q))
            return 1;
        item_delete(q);
    }
    return 0;
}
