#include "../include/function_names.h"
#include "../include/common.h"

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

typedef struct VHead {
    s16 d;
    s16 pad;
    void *ti;
} VHead;

typedef struct Item {
    s32 f0;
    s32 f4;
    VHead *vt;
} Item;

extern s64 actor_get_flags(Actor *);
extern void *EffectStunned_type(void);
extern void Effect_type(void);
extern void *FUN_0017b380(s32);
extern Item *EffectStunned_construct(void *, Actor *, s32);
extern void FUN_0011f1f0(void *, s32);
extern void *lib_dynamic_cast(void *, void *, s32, void *, void *, void *);

typedef List *(*GetListFn)(void *);
typedef Item *(*FindFn)(void *, void *);
typedef s32 (*AddFn)(void *, Item *);
typedef s32 (*TestFn)(void *);
typedef void (*DtorFn)(void *, s32);

#define VENT(o, off) ((VEntry *)((char *)(o)->vt + (off)))
#define GETLIST(o) (((GetListFn)VENT(o, 0x150)->f)((char *)(o) + VENT(o, 0x150)->d))

static inline s32 CanUse(Actor *a)
{
    return ((TestFn)VENT(a, 0x98)->f)((char *)a + VENT(a, 0x98)->d);
}

static inline Item *Find(Actor *a)
{
    List *l = GETLIST(a);
    VEntry *e = VENT(l, 0x20);
    char *o = (char *)l + e->d;

    return ((FindFn)e->f)(o, EffectStunned_type());
}

static inline s32 List_add(List *l, Item *p)
{
    return ((AddFn)VENT(l, 0x10)->f)((char *)l + VENT(l, 0x10)->d, p);
}

static inline void *Cast(Item *p)
{
    void *r = 0;

    if (p)
        r = lib_dynamic_cast(p->vt->ti, (void *)EffectStunned_type, 1, (char *)p + p->vt->d, (void *)Effect_type, p);
    return r;
}

s32 FUN_0011f010(Actor *self, s32 arg)
{
    Item *p;

    if (actor_get_flags(self) & 0x200000000)
        return 0;
    if (actor_get_flags(self) & 0x4000000000)
        return 0;
    if ((CanUse(self) ^ 1) & 1)
        return 0;
    p = 0;
    if (!Find(self)) {
        p = EffectStunned_construct(FUN_0017b380(0x78), self, arg);
        if (List_add(GETLIST(self), p))
            return 1;
    } else {
        void *c = Cast(Find(self));

        if (c)
            FUN_0011f1f0(c, arg);
    }
    if (p != 0)
        ((DtorFn)VENT(p, 0xA8)->f)((char *)p + ((VEntry *)((char *)p->vt + 0xA8))->d, 3);
    return 0;
}
