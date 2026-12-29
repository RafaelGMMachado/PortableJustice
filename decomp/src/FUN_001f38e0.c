#include "../include/function_names.h"
#include "../include/common.h"

/* Aplica o efeito de SpellStanceOfSteel no ator: renova a duracao e a forca se o efeito ja existe; senao cria um
   e o adiciona a lista do ator. Devolve 1 so quando adiciona. */
typedef struct VEntry {
    s16 d;
    s16 pad;
    void *f;
} VEntry;

typedef struct Item {
    char pad0[8];
    VEntry *vt;
    s32 end;   /* 0x0C: quadro em que acaba */
    s32 f10;
    f32 power; /* 0x14 */
    s32 f18;
} Item;

typedef struct List {
    VEntry *vt;
} List;

typedef struct Actor {
    VEntry *vt;
} Actor;

extern s32 D_003F736C;
extern void *FUN_0017b380(s32);
extern void *Power_EffectStanceOfSteel_type(void);
extern Item *Power_EffectStanceOfSteel_construct(void *, f32, f32, Actor *);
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

s32 FUN_001f38e0(Actor *self, f32 time, f32 power)
{
    Item *p;
    char *o;
    VEntry *e;

    if (!(actor_get_flags(self) & 0x100000)) return 0;
    o = (char *)GetList(self);
    e = VENT((List *)o, 0x20);
    o += e->d;
    p = ((FindFn)e->f)(o, Power_EffectStanceOfSteel_type());
    if (p != 0) {
        p->power = power;
        p->end = D_003F736C + (s32)(time * 60.0f);
        return 0;
    }
    p = Power_EffectStanceOfSteel_construct(FUN_0017b380(sizeof(Item)), time, power, self);
    if (ListAdd(GetList(self), p)) return 1;
    if (p != 0) ItemDel(p);
    return 0;
}
