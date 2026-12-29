/* FUN_00211380: fábrica da habilidade (SkillLassoCapture): apaga o item antigo da lista do ator, se houver, e cria um
 * novo (FUN_00211468, 0x1D4 bytes). Nomes são hipóteses. */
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

/* Item da lista do ator: vtable em +8, campos próprios depois. */
typedef struct Item {
    s32 f0;
    s32 f4;
    VEntry *vt;
    void *fC;
    s32 f10;
    void *f14;
} Item;

typedef List *(*GetListFn)(void *);
typedef Item *(*FindFn)(void *, void *);
typedef void (*DtorFn)(void *, s32);

#define VENT(o, off) ((VEntry *)((char *)(o)->vt + (off)))
#define GETLIST(o) (((GetListFn)VENT(o, 0x150)->f)((char *)(o) + VENT(o, 0x150)->d))

extern void *EffectLassoCapture_type(void);
extern void *FUN_0017b380(s32);
extern Item *SpellLassoCapture_construct(void *, s16, s32, void *, Actor *, void *);

Item *SkillLassoCapture_v5(void *skill, void *b, Actor *actor, s32 c, s16 d)
{
    List *l = GETLIST(actor);
    Item *p;
    {
        VEntry *e = VENT(l, 0x20);
        char *o = (char *)l + e->d;

        p = ((FindFn)e->f)(o, EffectLassoCapture_type());
    }
    if (p != 0)
        ((DtorFn)VENT(p, 0xA8)->f)((char *)p + VENT(p, 0xA8)->d, 3);
    return SpellLassoCapture_construct(FUN_0017b380(0x1D4), d, c, b, actor, skill);
}
