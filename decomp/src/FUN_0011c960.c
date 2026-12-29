#include "../include/function_names.h"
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
extern char Effect_type[];
extern s64 actor_get_flags(void *);
extern s32 lib_strcasecmp(char *, char *);
extern void *EffectFrozen_type(void);
extern void *FUN_0017b380(s32);
extern Item *EffectFrozen_construct(void *, Actor *, f32, s32, s32);
extern void FUN_0011d880(Alvo *, s32);
extern Alvo *lib_dynamic_cast(void *from, void *to, s32 pub, char *addr, void *sub, void *p);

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

    return ((FindFn)e->f)(o, EffectFrozen_type());
}

static inline Alvo *dcast(Item *p)
{
    VT0 *vt;

    if (!p)
        return 0;
    vt = (VT0 *)p->vt;
    return lib_dynamic_cast(vt->ti, EffectFrozen_type, 1, (char *)p + vt->off, Effect_type, p);
}

s32 FUN_0011c960(Actor *self, s32 a, s32 b, f32 f)
{
    Item *p;

    if (actor_get_flags(self) & ((s64)0x8000 << 23))
        return 0;
    if (!lib_strcasecmp(self->f2C, D_003CAB40) || !lib_strcasecmp(self->f2C, D_003CAB50))
        a = 0x3C;
    p = 0;
    if (!find_item(self)) {
        p = EffectFrozen_construct(FUN_0017b380(0x6C), self, f, a, b);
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
