#include "../include/function_names.h"
#include "../include/common.h"

/* Cria o componente de 0x74 bytes e o adiciona à lista do ator, se ainda não houver (hipótese). */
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

extern void *EffectLevelUp_type(void);
extern void *FUN_0017b380(s32);
extern s64 actor_get_flags(void *);
extern Item *EffectLevelUp_construct(void *, Actor *, s32);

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

s32 FUN_0012bd30(Actor *self, s32 arg)
{
    Item *p = 0;
    List *l;
    s32 r;

    if (actor_get_flags(self) & 0x800000)
        return 0;
    l = GETLIST(self);
    {
        VEntry *e = VENT(l, 0x20);
        char *o = (char *)l + e->d;

        r = ((FindFn)e->f)(o, EffectLevelUp_type());
    }
    if (!r) {
        p = EffectLevelUp_construct(FUN_0017b380(0x74), self, arg);
        if (List_add(GETLIST(self), p))
            return 1;
    }
    if (p != 0)
        ((DtorFn)VENT(p, 0xA8)->f)((char *)p + VENT(p, 0xA8)->d, 3);
    return 0;
}
