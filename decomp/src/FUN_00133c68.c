#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { s16 d; s16 i; void *(*f)(); } VE;
typedef s32 (*PFI)();
#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))

typedef struct Actor {
    char *vt;               /* 0x000 */
    char pad4[0x364];
    s32 type;               /* 0x368 */
    char pad36C[0x418];
    s32 f784;               /* 0x784 */
} Actor;

typedef struct Item {
    s32 a;
    s32 b;
    char *vt;               /* 0x08 */
} Item;

typedef struct { s32 kind; char pad[0xB4]; } Entry;
extern Entry D_006C2D60[];

void *FUN_0017b380(s32 size);
Item *EffectFlashIdle_construct(void *mem, Actor *owner);
void *EffectFlashIdle_type(void);

static inline void *get_list(Actor *a)
{
    VE *e = VENT(a, 0x150);
    return e->f((char *)a + e->d);
}

static inline s32 has_item(Actor *a)
{
    void *obj = get_list(a);
    VE *e = VENT(obj, 0x20);
    char *self = (char *)obj + e->d;
    return ((PFI)e->f)(self, EffectFlashIdle_type());
}

static inline s32 list_add(Actor *a, Item *it)
{
    void *obj = get_list(a);
    VE *e = VENT(obj, 0x10);
    return ((PFI)e->f)((char *)obj + e->d, it);
}

static inline void item_delete(Item *it)
{
    if (it) {
        VE *e = (VE *)(it->vt + 0xA8);
        e->f((char *)it + e->d, 3);
    }
}

s32 FUN_00133c68(Actor *a)
{
    Item *it = 0;

    if (D_006C2D60[a->type].kind == 4 && a->f784 == 0) {
        if (has_item(a))
            return 0;
        it = EffectFlashIdle_construct(FUN_0017b380(0x74), a);
        if (list_add(a, it))
            return 1;
    }
    item_delete(it);
    return 0;
}
