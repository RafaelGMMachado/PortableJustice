#include "../include/common.h"

/* Liga/atualiza o componente de 0x6C bytes (classe de FUN_00381eb8) no ator (hipótese). */
typedef struct VEntry {
    s16 d;
    s16 pad;
    void *f;
} VEntry;

typedef struct Actor {
    VEntry *vt;
    char pad4[0x28];
    char *f2C;
} Actor;

typedef struct List {
    VEntry *vt;
} List;

typedef struct Item {
    s32 f0;
    s32 f4;
    VEntry *vt;
} Item;

typedef struct {
    s16 off;
    s16 pad;
    void *ti;
} VT0;

typedef struct Alvo Alvo;

extern char D_003CAB40[];
extern char D_003CAB50[];
extern char FUN_00381d38[];
extern s64 FUN_00188fc8(void *);
extern s32 FUN_00378d18(char *, char *);
extern void *FUN_00381eb8(void);
extern void *FUN_0017b380(s32);
extern Item *FUN_0011cb50(void *, Actor *, f32, s32, s32);
extern void FUN_0011d880(Alvo *, s32);
extern Alvo *FUN_00346850(void *from, void *to, s32 pub, char *addr, void *sub, void *p);

typedef List *(*GetListFn)(void *);
typedef Item *(*FindFn)(void *, void *);
typedef s32 (*AddFn)(void *, Item *);
typedef void (*DtorFn)(void *, s32);

#define VENT(o, off) ((VEntry *)((char *)(o)->vt + (off)))
#define GETLIST(o) (((GetListFn)VENT(o, 0x150)->f)((char *)(o) + VENT(o, 0x150)->d))

static inline s32 List_add(List *l, Item *p)
{
    return ((AddFn)VENT(l, 0x10)->f)((char *)l + VENT(l, 0x10)->d, p);
}

static inline Item *find_item(Actor *self)
{
    List *l = GETLIST(self);
    VEntry *e = VENT(l, 0x20);
    char *o = (char *)l + e->d;

    return ((FindFn)e->f)(o, FUN_00381eb8());
}

static inline Alvo *dcast(Item *p)
{
    VT0 *vt;

    if (!p)
        return 0;
    vt = (VT0 *)p->vt;
    return FUN_00346850(vt->ti, FUN_00381eb8, 1, (char *)p + vt->off, FUN_00381d38, p);
}

s32 FUN_0011c960(Actor *self, s32 a, s32 b, f32 f)
{
    Item *p;

    if (FUN_00188fc8(self) & ((s64)0x8000 << 23))
        return 0;
    if (!FUN_00378d18(self->f2C, D_003CAB40) || !FUN_00378d18(self->f2C, D_003CAB50))
        a = 0x3C;
    p = 0;
    if (!find_item(self)) {
        p = FUN_0011cb50(FUN_0017b380(0x6C), self, f, a, b);
        if (List_add(GETLIST(self), p))
            return 1;
    } else {
        Alvo *q = dcast(find_item(self));

        if (q)
            FUN_0011d880(q, a);
    }
    if (p != 0)
        ((DtorFn)VENT(p, 0xA8)->f)((char *)p + VENT(p, 0xA8)->d, 3);
    return 0;
}
