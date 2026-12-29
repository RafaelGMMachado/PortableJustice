#include "../include/function_names.h"
typedef struct VEntry {
    short d;
    short pad;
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

extern void *FUN_0017b380(int);
extern void *EffectSpawnGlassDebris_type(void);
extern Item *EffectSpawnGlassDebris_construct(void *, Actor *);

typedef List *(*GetListFn)(void *);
typedef int (*HasFn)(void *, void *);
typedef int (*AddFn)(void *, Item *);
typedef void (*DelFn)(void *, int);

#define VENT(o, off) ((VEntry *)((char *)(o)->vt + (off)))

static inline List *GetList(Actor *a)
{
    return ((GetListFn)VENT(a, 0x150)->f)((char *)a + VENT(a, 0x150)->d);
}

static inline int ListAdd(List *l, Item *p)
{
    return ((AddFn)VENT(l, 0x10)->f)((char *)l + VENT(l, 0x10)->d, p);
}

int FUN_0013dcd8(Actor *self)
{
    Item *p;
    char *o;
    VEntry *e;

    o = (char *)GetList(self);
    e = VENT((List *)o, 0x20);
    o += e->d;
    if (((HasFn)e->f)(o, EffectSpawnGlassDebris_type())) {
        return 0;
    }
    p = EffectSpawnGlassDebris_construct(FUN_0017b380(0xC), self);
    if (ListAdd(GetList(self), p)) {
        return 1;
    }
    if (p != 0) {
        ((DelFn)VENT(p, 0xA8)->f)((char *)p + VENT(p, 0xA8)->d, 3);
    }
    return 0;
}
