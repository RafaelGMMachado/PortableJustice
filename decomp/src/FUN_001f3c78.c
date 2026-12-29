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
} Item;

typedef struct List {
    VEntry *vt;
} List;

typedef struct Actor {
    VEntry *vt;
} Actor;

extern void *FUN_0017b380(s32);
extern void *Power_EffectSwapPlayer_type(void);
extern Item *Power_EffectSwapPlayer_construct(void *, Actor *);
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

s32 FUN_001f3c78(Actor *self)
{
    Item *p;
    char *o;
    VEntry *e;

    if (!(actor_get_flags(self) & 0x100000)) return 0;
    o = (char *)GetList(self);
    e = VENT((List *)o, 0x20);
    o += e->d;
    p = ((FindFn)e->f)(o, Power_EffectSwapPlayer_type());
    if (p != 0) ItemDel(p);
    p = Power_EffectSwapPlayer_construct(FUN_0017b380(0x6C), self);
    if (ListAdd(GetList(self), p)) return 1;
    if (p != 0) ItemDel(p);
    return 0;
}
