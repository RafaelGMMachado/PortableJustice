/* FUN_0012ef80: cria um objeto (new de 0x24 bytes) e o entrega ao recipiente de self; se for recusado, apaga. */
#include "../include/function_names.h"
typedef short s16;
typedef int s32;
typedef float f32;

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
    SelfVtbl *vtbl;
} Self;

typedef struct {
    ListVtbl *vtbl;
} List;

typedef struct {
    char pad0[8];
    ObjVtbl *vtbl; /* 0x08 */
} Obj;

typedef List *(*GetListFn)(void *);
typedef s32 (*AddFn)(void *, Obj *);
typedef void (*DtorFn)(void *, s32);

extern void *FUN_0017b380(s32 size);
#ifdef __mips__
extern Obj *EffectSparkles_construct(void *mem, Self *owner, s32 a, s32 b, f32 x, f32 y, s32 c);
#else
extern Obj *EffectSparkles_construct(void *mem, f32 x, Self *owner, s32 a, s32 b, f32 y, s32 c);
#endif

s32 FUN_0012ef80(Self *self, s32 a, s32 b, s32 c, f32 x, f32 y) {
#ifdef __mips__
    Obj *obj = EffectSparkles_construct(FUN_0017b380(0x24), self, a, b, x, y, c);
#else
    Obj *obj = EffectSparkles_construct(FUN_0017b380(0x24), x, self, a, b, y, c);
#endif
    VEntry *e = &self->vtbl->getList;
    List *list = ((GetListFn)e->pfn)((char *)self + e->delta);
    VEntry *e2 = &list->vtbl->add;

    if (((AddFn)e2->pfn)((char *)list + e2->delta, obj)) {
        return 1;
    }
    if (obj) {
        VEntry *d = &obj->vtbl->destroy;
        ((DtorFn)d->pfn)((char *)obj + d->delta, 3);
    }
    return 0;
}
