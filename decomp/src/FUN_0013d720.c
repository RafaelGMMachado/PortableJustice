#include "../include/function_names.h"
#include "../include/common.h"

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Item { s32 f0; s32 f4; VE *vt; } Item;
extern void *FUN_0017b380(s32);
#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
static inline void *o_150(void *o) { VE *e = VENT(o, 0x150); return ((void *(*)(void *))e->f)((char *)o + e->d); }
static inline s32 list_add(void *l, Item *p) { VE *e = VENT(l, 0x10); return ((s32 (*)(void *, Item *))e->f)((char *)l + e->d, p); }
static inline void item_delete(Item *p) { if (p) ((void (*)(void *, s32))p->vt[21].f)((char *)p + p->vt[21].d, 3); }
#define FIND(self, key) ({ \
    char *l_ = o_150(self); \
    VE *e_ = VENT(l_, 0x20); \
    char *q_ = l_ + e_->d; \
    ((Item *(*)(void *, void *))e_->f)(q_, key()); })

typedef struct Actor { VE *vt; char p4[0x2C]; char **env; } Actor;
extern char D_003F7248[], D_003F7250[], D_003F7258[], D_003F7260[], D_003F7268[];
extern void *EffectConsoleScreen_type(void);
extern char *FUN_00185588(char **, char *, s32);
extern s32 lib_strcasecmp(char *, char *);
extern Item *EffectRoundConsoleScreen_construct(void *, Actor *, s32);

static inline s32 kind_of(Actor *self)
{
    char *s = FUN_00185588(self->env, D_003F7248, 0);

    if (s) {
        if (!lib_strcasecmp(s, D_003F7250))
            return 0;
        if (!lib_strcasecmp(s, D_003F7258))
            return 1;
        if (!lib_strcasecmp(s, D_003F7260))
            return 2;
        return lib_strcasecmp(s, D_003F7268) ? 4 : 3;
    }
    return 4;
}

/* Cria um item de 0x10 bytes na lista do ator, com a variante lida das propriedades. */
s32 FUN_0013d720(Actor *self)
{
    Item *p;
    s32 k;

    if (FIND(self, EffectConsoleScreen_type))
        return 0;
    k = kind_of(self);
    p = EffectRoundConsoleScreen_construct(FUN_0017b380(0x10), self, k);
    if (list_add(o_150(self), p))
        return 1;
    item_delete(p);
    return 0;
}
