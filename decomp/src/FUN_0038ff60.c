/* FUN_0038ff60: diz se a habilidade (SkillLassoSpin) pode ser usada pelo ator. Nomes são hipóteses. */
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

typedef struct Skill {
    char pad0[0x370];
    void *f370;     /* 0x370 */
} Skill;

extern s64 actor_get_flags(void *);
extern void *EffectNoLasso_type(void);

s32 SkillLassoYank_v8(Skill *self, Actor *actor)
{
    if (actor) {
        Item *p;

        if (actor_get_flags(actor) & ((s64)0x8000 << 23))
            return 0;
        {
            List *l = GETLIST(actor);
            VEntry *e = VENT(l, 0x20);
            char *o = (char *)l + e->d;

            p = ((FindFn)e->f)(o, EffectNoLasso_type());
        }
        if (p && *(int *)((char *)p + 0x10))
            return 0;
    }
    if (actor) return 1;
    return self->f370 != 0;
}
