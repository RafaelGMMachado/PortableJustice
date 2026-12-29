/* Fabrica: cria um item (0x48 bytes) para o ator e o adiciona a lista dele; se a adicao
 * falhar, destroi o item. */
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
extern Item *EffectSupermanStuckInKrypto_construct(void *, Actor *);

typedef List *(*GetListFn)(void *);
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

int FUN_001288a8(Actor *self)
{
    Item *p;

    p = EffectSupermanStuckInKrypto_construct(FUN_0017b380(0x48), self);
    if (ListAdd(GetList(self), p)) {
        return 1;
    }
    if (p != 0) {
        ((DelFn)VENT(p, 0xA8)->f)((char *)p + VENT(p, 0xA8)->d, 3);
    }
    return 0;
}
