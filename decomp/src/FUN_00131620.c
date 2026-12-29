/* FUN_00131620: se o personagem é o herói 1 no estado 15, cria o objeto e o entrega à lista; senão recusa. */
#include "../include/function_names.h"
typedef short s16;
typedef int s32;

typedef struct {
    s16 delta;
    s16 index;
    void *pfn;
} VEntry;

typedef struct {
    char pad0[0x150];
    VEntry getList; /* 0x150 */
} SelfVtbl;

typedef struct {
    char pad0[0x10];
    VEntry add; /* 0x10 */
} ListVtbl;

typedef struct {
    char pad0[0xA8];
    VEntry destroy; /* 0xA8 */
} ObjVtbl;

typedef struct {
    SelfVtbl *vtbl;       /* 0x000 */
    char pad4[0x368 - 4];
    s32 slot;             /* 0x368 */
    char pad36C[0x784 - 0x36C];
    s32 state;            /* 0x784 */
} Self;

typedef struct {
    ListVtbl *vtbl;
} List;

typedef struct {
    char pad0[8];
    ObjVtbl *vtbl; /* 0x08 */
} Obj;

typedef struct {
    s32 hero;
    char pad4[0xB8 - 4];
} Player;

typedef List *(*GetListFn)(void *);
typedef s32 (*AddFn)(void *, Obj *);
typedef void (*DtorFn)(void *, s32);

extern Player D_006C2D60[];
extern void *FUN_0017b380(s32 size);
extern Obj *EffectManhunterBlock_construct(void *mem, Self *owner);

s32 FUN_00131620(Self *self) {
    Obj *obj = 0;

    if (D_006C2D60[self->slot].hero == 1 && self->state == 15) {
        VEntry *e;
        List *list;
        VEntry *e2;

        obj = EffectManhunterBlock_construct(FUN_0017b380(0x10), self);
        e = &self->vtbl->getList;
        list = ((GetListFn)e->pfn)((char *)self + e->delta);
        e2 = &list->vtbl->add;
        if (((AddFn)e2->pfn)((char *)list + e2->delta, obj)) {
            return 1;
        }
    }
    if (obj) {
        VEntry *d = &obj->vtbl->destroy;
        ((DtorFn)d->pfn)((char *)obj + d->delta, 3);
    }
    return 0;
}
