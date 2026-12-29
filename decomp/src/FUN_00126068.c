/* FUN_00126068 (casou 51/51): cria um objeto (new de 96 bytes) e o entrega ao recipiente de self; se for recusado, apaga. */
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
extern Obj *EffectDropIceChunk_construct(void *mem, Self *owner, s32 a, s32 b, f32 f, s32 c);
#else
extern Obj *EffectDropIceChunk_construct(void *mem, Self *owner, s32 a, s32 b, s32 c, f32 f);
#endif

s32 FUN_00126068(Self *self, s32 a, s32 b, s32 c, f32 f) {
#ifdef __mips__
    Obj *obj = EffectDropIceChunk_construct(FUN_0017b380(0x60), self, a, b, f, c);
#else
    Obj *obj = EffectDropIceChunk_construct(FUN_0017b380(0x60), self, a, b, c, f);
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
