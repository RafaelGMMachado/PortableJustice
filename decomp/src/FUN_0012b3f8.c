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

typedef struct VT0 { s16 off; s16 pad; void *ti; } VT0;
extern char Effect_type[];
extern void *EffectFrozen_type(void);
extern void *EffectSteadyParticleStream_type(void);
extern void *EffectBunny_type(void);
extern Item *EffectSteadyParticleStream_construct(void *, void *, s32, s32, s32, s32, f32);
extern void *lib_dynamic_cast(void *from, void *to, s32 pub, char *addr, void *sub, void *p);

static inline void *dcast(Item *p)
{
    VT0 *vt;

    if (!p)
        return 0;
    vt = (VT0 *)p->vt;
    return lib_dynamic_cast(vt->ti, EffectFrozen_type, 1, (char *)p + vt->off, Effect_type, p);
}

/* Cria um item de 0x34 bytes na lista do ator, se nenhum dos tipos incompativeis estiver nela. */
s32 FUN_0012b3f8(void *self, s32 a, f32 t, s32 b, s32 c, s32 d)
{
    Item *p = 0;

    if (dcast(FIND(self, EffectFrozen_type)))
        return 0;
    if (!FIND(self, EffectSteadyParticleStream_type)) {
        if (FIND(self, EffectBunny_type))
            return 0;
        p = EffectSteadyParticleStream_construct(FUN_0017b380(0x34), self, a, b, c, d, t);
        if (list_add(o_150(self), p))
            return 1;
    }
    item_delete(p);
    return 0;
}
