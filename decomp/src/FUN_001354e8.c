/* Hypothesis: FUN_001354e8(self, slot) creates an item attached to the actor and adds it to the
   actor's list, unless one of that kind is already there (it is only marked then). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEntry {
    s16 d;
    s16 pad;
    void *f;
} VEntry;

typedef struct Item {
    char pad0[8];
    VEntry *vt;             /* 0x08 */
    u32 b0 : 1;             /* 0x0C */
    u32 b1 : 1;
    u32 slot : 2;
    u32 b4 : 1;
} Item;

typedef struct List {
    VEntry *vt;
} List;

typedef struct Actor {
    VEntry *vt;
    char pad4[0x3DC - 4];
    s32 f3DC;               /* 0x3DC */
} Actor;

extern void *FUN_0017b380(s32);
extern void *EffectGlanternLift_type(void);
extern Item *EffectGlanternLift_construct(void *, Actor *);
extern void FUN_00135208(Item *);
extern s64 actor_get_flags(void *);

typedef List *(*GetListFn)(void *);
typedef Item *(*FindFn)(void *, void *);
typedef s32 (*AddFn)(void *, Item *);
typedef void (*DelFn)(void *, s32);

#define VENT(o, off) ((VEntry *)((char *)(o)->vt + (off)))

static inline List *GetList(Actor *a)
{
    return ((GetListFn)VENT(a, 0x150)->f)((char *)a + VENT(a, 0x150)->d);
}

static inline s32 ListAdd(List *l, Item *p)
{
    return ((AddFn)VENT(l, 0x10)->f)((char *)l + VENT(l, 0x10)->d, p);
}

static inline void ItemDel(Item *p)
{
    ((DelFn)VENT(p, 0xA8)->f)((char *)p + VENT(p, 0xA8)->d, 3);
}

s32 FUN_001354e8(Actor *self, s32 slot)
{
    Item *p;
    char *o;
    VEntry *e;

    if ((actor_get_flags(self) & 0x100000) && slot <= 0) {
        return 0;
    }
    o = (char *)GetList(self);
    e = VENT((List *)o, 0x20);
    o += e->d;
    {
        Item *found = ((FindFn)e->f)(o, EffectGlanternLift_type());

        if (found != 0) {
            found->b0 = 1;
            return 0;
        }
    }
    p = EffectGlanternLift_construct(FUN_0017b380(0x14), self);
    p->slot = slot;
    if (actor_get_flags(self) & 0x100000) {
        p->b1 = 1;
        p->b4 = self->f3DC != 0;
        FUN_00135208(p);
    }
    if (ListAdd(GetList(self), p)) {
        return 1;
    }
    if (p != 0) {
        ItemDel(p);
    }
    return 0;
}
