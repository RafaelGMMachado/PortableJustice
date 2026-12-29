/* FUN_001e6168: cria um objeto (new de 64 bytes) e o entrega ao recipiente de self; se for recusado, apaga. */
#include "../include/function_names.h"
typedef short s16;
typedef unsigned short u16;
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
extern Obj *Power_EffectShockWave_construct(void *mem, Self *owner, s32 a, f32 x, s32 b, s32 c, s32 d, u16 e, u16 f, s32 g);
#else
extern Obj *Power_EffectShockWave_construct(void *mem, Self *owner, s32 a, s32 b, s32 c, s32 d, u16 e, u16 f, f32 x, s32 g);
#endif

s32 FUN_001e6168(Self *self, s32 a, s32 b, s32 c, s32 d, u16 e16, u16 f16, s32 g, f32 x) {
#ifdef __mips__
    Obj *obj = Power_EffectShockWave_construct(FUN_0017b380(0x40), self, a, x, b, c, d, e16, f16, g);
#else
    Obj *obj = Power_EffectShockWave_construct(FUN_0017b380(0x40), self, a, b, c, d, e16, f16, x, g);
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
