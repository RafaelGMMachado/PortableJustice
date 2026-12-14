/* FUN_00290950 (casou 48/48): construtor de um componente; zera o vetor/estado e marca flags no dono. */
#include "../include/common.h"

typedef struct {
    f32 x, y, z;
} V3;

typedef struct {
    s32 a, b;
} Pair;

typedef struct {
    char pad0[8];
    s32 flags;      /* 0x08 */
    char padC[4];
    void *vtbl;     /* 0x10 */
    s32 f14;        /* 0x14 */
    s32 f18;        /* 0x18 */
    char data[0x30];/* 0x1C */
} Obj;

typedef struct Owner Owner;

extern void FUN_0027e0d8(Obj *self, Owner *owner);
extern void *FUN_00374bec(void *dst, s32 value, s32 size);
extern void FUN_00383760(Pair *dst, V3 *a, V3 *b);
extern s64 FUN_00188fc8(Owner *owner);
extern void FUN_00188fd0(Owner *owner, s64 flags);
extern char D_003BEE68[];

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

Obj *FUN_00290950(Obj *self, Owner *owner) {
    Pair *p = (Pair *)&self->f14;
    V3 a;
    V3 b;

    FUN_0027e0d8(self, owner);
    self->vtbl = D_003BEE68;
    p->a = 0;
    p->b = 0;
    FUN_00374bec(self->data, 0, 0x30);
    v3_set(&a, 0.0f, 0.0f, 0.0f);
    v3_set(&b, 0.0f, 1.0f, 0.0f);
    FUN_00383760(p, &a, &b);
    self->flags |= 0x10;
    FUN_00188fd0(owner, FUN_00188fc8(owner) | ((s64)0x8000 << 20));
    return self;
}
