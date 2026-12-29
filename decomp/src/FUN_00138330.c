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

extern void *ElectricShockwave_type(void);
extern Item *ElectricShockwave_construct(void *, void *, f32);

/* Cria um item de 0xF8 bytes na lista do ator, se ainda nao houver um desse tipo. */
s32 FUN_00138330(void *self, f32 t)
{
    Item *p;

    if (FIND(self, ElectricShockwave_type))
        return 0;
    p = ElectricShockwave_construct(FUN_0017b380(0xF8), self, t);
    if (list_add(o_150(self), p))
        return 1;
    item_delete(p);
    return 0;
}
