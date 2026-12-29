/* FUN_001f31e8: fabrica: cria o item (FUN_001f2970, 0x14 bytes) e o adiciona a lista do ator; se a adicao
   falhar, destroi o item. Nomes sao hipoteses. */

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

extern void *FUN_0017b380(s32);
extern Item *Power_EffectMirrorImage_construct(void *, f32, f32, void *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

static inline void *o_150(void *o) { VE *e = VENT(o, 0x150); return ((PFP)e->f)((char *)o + e->d); }

static inline s32 list_add(void *l, Item *p)
{
    VE *e = VENT(l, 0x10);

    return ((s32 (*)(void *, Item *))e->f)((char *)l + e->d, p);
}

s32 FUN_001f31e8(void *self, f32 a, f32 b)
{
    Item *p = Power_EffectMirrorImage_construct(FUN_0017b380(0x14), a, b, self);

    if (list_add(o_150(self), p))
        return 1;
    if (p)
        ((void (*)(void *, s32))p->vt[21].f)((char *)p + p->vt[21].d, 3);
    return 0;
}
