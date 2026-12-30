/* FUN_0011eb58: fabrica: se a lista do ator ainda nao tem o item, cria um (FUN_0011ec78, 48 bytes) e o adiciona. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/target_mask.h"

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

extern void *EffectCharmed_type(void);
extern void *FUN_0017b380(s32);
#ifdef __mips__
extern Item *EffectCharmed_construct(void *, Actor *, s32, s32, s32);
#else
extern Item *EffectCharmed_construct(void *, Actor *, long long, s32, s32);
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

s32 FUN_0011eb58(Actor *self, TargetMask a, s32 b, s32 c)
{
    Item *p = 0;
    List *l;
    s32 r;

    l = GETLIST(self);
    {
        VEntry *e = VENT(l, 0x20);
        char *o = (char *)l + e->d;

        r = ((FindFn)e->f)(o, EffectCharmed_type());
    }
    if (!r) {
        p = EffectCharmed_construct(FUN_0017b380(0x30), self, a, b, c);
        if (List_add(GETLIST(self), p))
            return 1;
    }
    if (p != 0)
        ((DtorFn)VENT(p, 0xA8)->f)((char *)p + VENT(p, 0xA8)->d, 3);
    return 0;
}
