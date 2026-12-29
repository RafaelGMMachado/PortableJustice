/* Fabrica: se a lista do ator ainda nao tem um item deste tipo, cria um (0x34 bytes) e
 * o adiciona; se a adicao falhar, destroi o item. */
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
extern void *EffectMarsLamp_type(void);
extern Item *EffectMarsLamp_construct(void *, Actor *, int);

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

int FUN_001233b0(Actor *self, int arg)
{
    Item *p;
    char *o;
    VEntry *e;

    o = (char *)GetList(self);
    e = VENT((List *)o, 0x20);
    o += e->d;
    if (((HasFn)e->f)(o, EffectMarsLamp_type())) {
        return 0;
    }
    p = EffectMarsLamp_construct(FUN_0017b380(0x34), self, arg);
    if (!ListAdd(GetList(self), p)) {
        if (p != 0) {
            ((DelFn)VENT(p, 0xA8)->f)((char *)p + VENT(p, 0xA8)->d, 3);
        }
        return 0;
    }
    return 1;
}
