#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VE {
    s16 d;
    s16 pad;
    void *(*get)(void *);
} VE;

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
} Item;

extern void *EffectHyperCube_type(void);
extern void *FUN_0017b380(s32);
extern Item *EffectHyperCube_construct(void *, VObj *);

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

s32 FUN_00127298(VObj *self)
{
    Item *item = 0;
    VObj *o = get_owner(self);
    VQ *e = (VQ *)(o->vtbl + 0x20);
    char *thisp = (char *)o + e->d;

    if (!e->call(thisp, EffectHyperCube_type())) {
        VObj *p;
        VQ *q;

        item = EffectHyperCube_construct(FUN_0017b380(224), self);
        p = get_owner(self);
        q = (VQ *)(p->vtbl + 0x10);
        if (q->call((char *)p + q->d, item)) {
            return 1;
        }
    }
    delete_item(item);
    return 0;
}
