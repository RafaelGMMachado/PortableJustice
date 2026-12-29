#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VE {
    s16 d;
    s16 pad;
    void *(*get)(void *);
} VE;

typedef struct VH {
    s16 d;
    s16 pad;
    void *(*call)(void *, void *);
} VH;

typedef struct VQ {
    s16 d;
    s16 pad;
    s32 (*call)(void *, void *);
} VQ;

typedef struct VD {
    s16 d;
    s16 pad;
    void (*destroy)(void *, s32);
} VD;

typedef struct {
    char *vtbl;
} VObj;

typedef struct {
    char pad000[8];
    /* 0x08 */ char *vtbl;
    /* 0x0C */ s32 value;
} Item;

extern void *EffectProjectileRemnant_type(void);
extern void *FUN_0017b380(s32);
extern Item *EffectProjectileRemnant_construct(void *, VObj *);
extern void FUN_00381ad0(s32 *, void *);

static inline VObj *get_owner(VObj *self)
{
    VE *e = (VE *)(self->vtbl + 0x150);
    return e->get((char *)self + e->d);
}

static inline void delete_item(Item *item)
{
    if (item) {
        VD *e = (VD *)(item->vtbl + 0xA8);
        e->destroy((char *)item + e->d, 3);
    }
}

s32 FUN_00136da8(VObj *self, void *value)
{
    Item *found;
    VObj *o = get_owner(self);
    VH *e = (VH *)(o->vtbl + 0x20);
    char *thisp = (char *)o + e->d;

    found = e->call(thisp, EffectProjectileRemnant_type());
    if (!found) {
        Item *item;
        VObj *p;
        VQ *q;

        item = EffectProjectileRemnant_construct(FUN_0017b380(0x20), self);
        p = get_owner(self);
        q = (VQ *)(p->vtbl + 0x10);
        if (q->call((char *)p + q->d, item)) {
            FUN_00381ad0(&item->value, value);
            return 1;
        }
        delete_item(item);
        return 0;
    }
    FUN_00381ad0(&found->value, value);
    return 0;
}
