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

extern void *EffectTakeLittlePlayerDamage_type(void);
extern void *FUN_0017b380(s32);
extern Item *EffectTakeLittlePlayerDamage_construct(void *, f32, Actor *);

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

s32 FUN_00135d40(f32 arg, Actor *self)
{
    Item *p = 0;
    List *l;
    s32 r;

    l = GETLIST(self);
    {
        VEntry *e = VENT(l, 0x20);
        char *o = (char *)l + e->d;

        r = ((FindFn)e->f)(o, EffectTakeLittlePlayerDamage_type());
    }
    if (!r) {
        p = EffectTakeLittlePlayerDamage_construct(FUN_0017b380(0x10), arg, self);
        if (List_add(GETLIST(self), p))
            return 1;
    }
    if (p != 0)
        ((DtorFn)VENT(p, 0xA8)->f)((char *)p + VENT(p, 0xA8)->d, 3);
    return 0;
}
