/* Fábrica: se o tipo do ator permite, cria o item e o põe na lista; se não entrar, apaga. */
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
    char pad4[0x364];
    int f368;
    char pad36C[0x418];
    int f784;
} Actor;

typedef struct Def {
    int kind;
    char pad[0xB4];
} Def;

extern Def D_006C2D60[];
extern void *FUN_0017b380(int);
extern Item *EffectGlanternBlock_construct(void *, Actor *);

typedef List *(*GetListFn)(void *);
typedef int (*AddFn)(void *, Item *);
typedef void (*DelFn)(void *, int);

#define VENT(o, off) ((VEntry *)((char *)(o)->vt + (off)))

static inline int kind_ok(int kind)
{
    int ok = 0;

    if (kind == 5) goto yes;
    if (kind == 7) goto yes;
    if (kind != 8) goto no;
yes:
    ok = 1;
no:
    return ok;
}

int FUN_00132420(Actor *self)
{
    Item *p = 0;

    if (kind_ok(D_006C2D60[self->f368].kind) && self->f784 == 0xF) {
        List *l;
        p = EffectGlanternBlock_construct(FUN_0017b380(0x18), self);
        l = ((GetListFn)VENT(self, 0x150)->f)((char *)self + VENT(self, 0x150)->d);
        if (((AddFn)VENT(l, 0x10)->f)((char *)l + VENT(l, 0x10)->d, p)) {
            return 1;
        }
    }
    if (p != 0) {
        ((DelFn)VENT(p, 0xA8)->f)((char *)p + VENT(p, 0xA8)->d, 3);
    }
    return 0;
}
