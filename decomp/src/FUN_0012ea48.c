/* FUN_0012ea48: fabrica: se a lista do ator ainda nao tem o item, cria um (FUN_0012e5d8, 56 bytes) e o adiciona. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEntry {
    s16 d;
    s16 pad;
    void *f;
} VEntry;

typedef struct Actor {
    VEntry *vt;
} Actor;

typedef struct List {
    VEntry *vt;
} List;

typedef struct Item {
    s32 f0;
    s32 f4;
    VEntry *vt;
} Item;

extern void *EffectPlayerRegenerate_type(void);
extern void *FUN_0017b380(s32);
#ifdef __mips__
extern Item *EffectPlayerRegenerate_construct(void *, Actor *, f32, f32, s16, s16, f32, f32, s16, s16, f32);
#else
extern Item *EffectPlayerRegenerate_construct(void *, Actor *, s16, s16, s16, s16, f32, f32, f32, f32, f32);
#endif

typedef List *(*GetListFn)(void *);
typedef s32 (*FindFn)(void *, void *);
typedef s32 (*AddFn)(void *, Item *);
typedef void (*DtorFn)(void *, s32);

#define VENT(o, off) ((VEntry *)((char *)(o)->vt + (off)))
#define GETLIST(o) (((GetListFn)VENT(o, 0x150)->f)((char *)(o) + VENT(o, 0x150)->d))

static inline s32 List_add(List *l, Item *p)
{
    return ((AddFn)VENT(l, 0x10)->f)((char *)l + VENT(l, 0x10)->d, p);
}

s32 FUN_0012ea48(Actor *self, s16 a, s16 b, s16 c, s16 d, f32 x, f32 y, f32 u, f32 v, f32 z)
{
    Item *p;
    List *l;
    s32 r;

    l = GETLIST(self);
    {
        VEntry *e = VENT(l, 0x20);
        char *o = (char *)l + e->d;

        r = ((FindFn)e->f)(o, EffectPlayerRegenerate_type());
    }
    if (r)
        return 0;
#ifdef __mips__
    p = EffectPlayerRegenerate_construct(FUN_0017b380(0x38), self, x, y, a, b, u, v, c, d, z);
#else
    p = EffectPlayerRegenerate_construct(FUN_0017b380(0x38), self, a, b, c, d, x, y, u, v, z);
#endif
    if (List_add(GETLIST(self), p))
        return 1;
    if (p != 0)
        ((DtorFn)VENT(p, 0xA8)->f)((char *)p + VENT(p, 0xA8)->d, 3);
    return 0;
}
