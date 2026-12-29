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
extern Item *EffectScriptMsgRun_construct(void *, Actor *, int);

typedef List *(*GetListFn)(void *);
typedef int (*AddFn)(void *, Item *);
typedef void (*DelFn)(void *, int);

#define VENT(o, off) ((VEntry *)((char *)(o)->vt + (off)))

int FUN_001399d8(Actor *self, int a1)
{
    Item *p;
    List *l;

    p = EffectScriptMsgRun_construct(FUN_0017b380(0x1C), self, a1);
    l = ((GetListFn)VENT(self, 0x150)->f)((char *)self + VENT(self, 0x150)->d);
    if (((AddFn)VENT(l, 0x10)->f)((char *)l + VENT(l, 0x10)->d, p))
        return 1;
    if (p != 0)
        ((DelFn)VENT(p, 0xA8)->f)((char *)p + VENT(p, 0xA8)->d, 3);
    return 0;
}
