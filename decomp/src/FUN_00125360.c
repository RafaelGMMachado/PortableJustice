#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 {
    f32 x, y, z;
} V3;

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

extern void *EffectHydrantWaterSpray_type(void);
extern void *FUN_0017b380(s32);
extern Item *EffectHydrantWaterSpray_construct(void *, VObj *, BYREF(V3), BYREF(V3));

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

s32 FUN_00125360(VObj *self, BYREF_PARAM(V3, pos), BYREF_PARAM(V3, dir))
{ BYREF_LOCAL(V3, pos) BYREF_LOCAL(V3, dir)
    Item *item = 0;
    VObj *o = get_owner(self);
    VQ *e = (VQ *)(o->vtbl + 0x20);
    char *thisp = (char *)o + e->d;

    if (!e->call(thisp, EffectHydrantWaterSpray_type())) {
        VObj *p;
        VQ *q;

        item = EffectHydrantWaterSpray_construct(FUN_0017b380(0x38), self, BYREF_ARG(pos), BYREF_ARG(dir));
        p = get_owner(self);
        q = (VQ *)(p->vtbl + 0x10);
        if (q->call((char *)p + q->d, item)) {
            return 1;
        }
    }
    delete_item(item);
    return 0;
}
