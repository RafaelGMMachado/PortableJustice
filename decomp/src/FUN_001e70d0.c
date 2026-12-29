/* FUN_001e70d0: fabrica do SpellPolymorph (0x20 bytes): se o ator nao tem nenhum dos dois efeitos que o
   impedem, cria e adiciona a lista dele. Nomes sao hipoteses. */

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

extern void *Power_EffectPolymorph_type(void);
extern void *EffectBunny_type(void);
extern void *FUN_0017b380(s32);
extern Item *Power_EffectPolymorph_construct(void *, void *, s32, s32, f32);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

static inline void *o_150(void *o) { VE *e = VENT(o, 0x150); return ((PFP)e->f)((char *)o + e->d); }

static inline s32 list_add(void *l, Item *p)
{
    VE *e = VENT(l, 0x10);

    return ((s32 (*)(void *, Item *))e->f)((char *)l + e->d, p);
}

s32 spell_polymorph_cast(void *self, s32 a, s32 b, f32 t)
{
    Item *p = 0;
    s32 r;

    {
        char *l = o_150(self);
        VE *e = VENT(l, 0x20);
        char *q = l + e->d;

        r = ((s32 (*)(void *, void *))e->f)(q, Power_EffectPolymorph_type());
    }
    if (!r) {
        {
            char *l = o_150(self);
            VE *e = VENT(l, 0x20);
            char *q = l + e->d;

            r = ((s32 (*)(void *, void *))e->f)(q, EffectBunny_type());
        }
        if (r)
            return 0;
        p = Power_EffectPolymorph_construct(FUN_0017b380(0x20), self, a, b, t);
        if (list_add(o_150(self), p))
            return 1;
    }
    if (p)
        ((void (*)(void *, s32))p->vt[21].f)((char *)p + p->vt[21].d, 3);
    return 0;
}
