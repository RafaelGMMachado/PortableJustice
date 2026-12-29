/* Fábrica condicionada (tipo 6): marca o item já existente ou cria e adiciona um novo. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEntry {
    s16 d;
    s16 pad;
    void *f;
} VEntry;

typedef struct Item {
    char pad0[8];
    VEntry *vt;
    s32 fC;
} Item;

typedef struct List {
    VEntry *vt;
} List;

typedef struct Actor {
    VEntry *vt;
    char pad4[0x364];
    s32 f368;
    char pad36C[0x418];
    s32 f784;
    char pad788[4];
    s32 f78C;
} Actor;

typedef struct Def {
    s32 kind;
    char pad[0xB4];
} Def;

extern Def D_006C2D60[];
extern void *EffectZatannaFly_type(void);
extern void *FUN_0017b380(s32);
extern Item *EffectZatannaFly_construct(void *, Actor *);

typedef List *(*GetListFn)(void *);
typedef Item *(*FindFn)(void *, void *);
typedef s32 (*AddFn)(void *, Item *);
typedef void (*DelFn)(void *, s32);

#define VENT(o, off) ((VEntry *)((char *)(o)->vt + (off)))
#define GETLIST(o) (((GetListFn)VENT(o, 0x150)->f)((char *)(o) + VENT(o, 0x150)->d))

static inline s32 List_add(List *l, Item *p)
{
    return ((AddFn)VENT(l, 0x10)->f)((char *)l + VENT(l, 0x10)->d, p);
}

s32 FUN_001331e8(Actor *self)
{
    if (D_006C2D60[self->f368].kind == 6 &&
        (self->f78C == 8 || self->f784 == 8 || self->f784 == 6)) {
        List *l;
        Item *old;
        Item *p;

        l = GETLIST(self);
        {
            VEntry *e = VENT(l, 0x20);
            char *o = (char *)l + e->d;

            old = ((FindFn)e->f)(o, EffectZatannaFly_type());
        }
        if (old) {
            old->fC |= 1;
            return 0;
        }
        p = EffectZatannaFly_construct(FUN_0017b380(0x10), self);
        if (List_add(GETLIST(self), p))
            return 1;
        if (p != 0)
            ((DelFn)VENT(p, 0xA8)->f)((char *)p + VENT(p, 0xA8)->d, 3);
        return 0;
    }
    return 0;
}
