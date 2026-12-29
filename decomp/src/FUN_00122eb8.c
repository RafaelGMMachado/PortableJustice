#include "../include/function_names.h"
#include "../include/common.h"

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Item { s32 f0; s32 f4; VE *vt; } Item;
extern void *FUN_0017b380(s32);
#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
static inline void *o_150(void *o) { VE *e = VENT(o, 0x150); return ((void *(*)(void *))e->f)((char *)o + e->d); }
static inline s32 list_add(void *l, Item *p) { VE *e = VENT(l, 0x10); return ((s32 (*)(void *, Item *))e->f)((char *)l + e->d, p); }
static inline void item_delete(Item *p) { if (p) ((void (*)(void *, s32))p->vt[21].f)((char *)p + p->vt[21].d, 3); }
#define FIND(self, key) ({ \
    char *l_ = o_150(self); \
    VE *e_ = VENT(l_, 0x20); \
    char *q_ = l_ + e_->d; \
    ((Item *(*)(void *, void *))e_->f)(q_, key()); })

extern void *EffectBlink_type(void);
extern Item *EffectBlink_construct(void *, void *, s32, s32);

/* Troca o item da lista do ator: apaga o existente e cria outro de 0x18 bytes. */
s32 FUN_00122eb8(void *self, s32 a, s32 b)
{
    Item *p = FIND(self, EffectBlink_type);

    item_delete(p);
    p = EffectBlink_construct(FUN_0017b380(0x18), self, a, b);
    if (list_add(o_150(self), p))
        return 1;
    item_delete(p);
    return 0;
}
