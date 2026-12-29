#include "../include/function_names.h"
#include "../include/common.h"

/* Se o ator for do tipo 4 no estado 0xF, cria um item e poe na lista dele (hipotese). */
struct VEnt__FUN_0012f750 {
    s16 d;
    s16 idx;
    void *(*fn)(void *self);
};
struct VAdd__FUN_0012f750 {
    s16 d;
    s16 idx;
    s32 (*fn)(void *self, void *item);
};
struct VDel__FUN_0012f750 {
    s16 d;
    s16 idx;
    void (*fn)(void *self, s32 flags);
};
struct Actor__FUN_0012f750 {
    char *vt;
    char p4[0x364];
    s32 f368;
    char p36c[0x418];
    s32 f784;
};
struct List__FUN_0012f750 {
    char *vt;
};
struct Item__FUN_0012f750 {
    char p0[8];
    char *vt;
};
struct Slot__FUN_0012f750 {
    s32 type;
    char p4[0xB4];
};
extern struct Slot__FUN_0012f750 D_006C2D60[];
extern void *FUN_0017b380(s32 size);
extern struct Item__FUN_0012f750 *EffectFlashBlock_construct(void *mem, struct Actor__FUN_0012f750 *actor);

static inline struct List__FUN_0012f750 *list__FUN_0012f750(struct Actor__FUN_0012f750 *a)
{
    struct VEnt__FUN_0012f750 *e = (struct VEnt__FUN_0012f750 *)(a->vt + 0x150);
    return (struct List__FUN_0012f750 *)e->fn((char *)a + e->d);
}

static inline s32 add__FUN_0012f750(struct List__FUN_0012f750 *l, struct Item__FUN_0012f750 *item)
{
    struct VAdd__FUN_0012f750 *e = (struct VAdd__FUN_0012f750 *)(l->vt + 0x10);
    return e->fn((char *)l + e->d, item);
}

static inline void delete__FUN_0012f750(struct Item__FUN_0012f750 *item)
{
    if (item != 0) {
        struct VDel__FUN_0012f750 *e = (struct VDel__FUN_0012f750 *)(item->vt + 0xA8);
        e->fn((char *)item + e->d, 3);
    }
}

s32 FUN_0012f750(struct Actor__FUN_0012f750 *actor)
{
    struct Item__FUN_0012f750 *item = 0;

    if (D_006C2D60[actor->f368].type == 4 && actor->f784 == 0xF) {
        item = EffectFlashBlock_construct(FUN_0017b380(0x28), actor);
        if (add__FUN_0012f750(list__FUN_0012f750(actor), item))
            return 1;
    }
    delete__FUN_0012f750(item);
    return 0;
}
