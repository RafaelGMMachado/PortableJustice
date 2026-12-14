/* FUN_002f9540: construtor de uma classe derivada do ator base FUN_00188550 (hipótese). */
#include "../include/common.h"

typedef struct {
    f32 x, y, z;
} V3;

typedef struct Self {
    void *vtbl;
    char pad04[0x58 - 0x04];
    s32 f58;
    s16 f5C;
    f32 f60;
    V3 f64;
    s32 f70;
    char sub74[0xB8 - 0x74];
    void *fB8;
    void *fBC;
} Self;

extern char D_003F9C58[];
extern char D_003C4D60[];
extern char D_003E8D20[];
extern char D_003E8EB8[];
extern char D_003E8ED0[];
extern char D_003E8EE0[];

extern void FUN_00188550(Self *, void *, V3 *, s32);
extern char *FUN_001a5ad0(char *, char *, char *);
extern void FUN_00181ce8(Self *);
extern s64 FUN_00188fc8(Self *);
extern void FUN_00188fd0(Self *, s64);
extern void *FUN_00176f38(char *, char *, s32);

static inline void v3_init(V3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

Self *FUN_002f9540(Self *self)
{
    V3 pos;
    V3 zero;

    v3_init(&pos, 0.0f, 0.0f, 0.0f);
    FUN_00188550(self, D_003F9C58, &pos, 0);
    self->vtbl = D_003C4D60;
    v3_init(&self->f64, 0.0f, 0.0f, 0.0f);
    FUN_001a5ad0(self->sub74, D_003E8D20, D_003E8EB8);
    FUN_00181ce8(self);
    FUN_00188fd0(self, FUN_00188fc8(self) | 0x20000200);
    self->fBC = FUN_00176f38(D_003E8D20, D_003E8ED0, 1);
    self->fB8 = FUN_00176f38(D_003E8D20, D_003E8EE0, 1);
    self->f60 = 8.0f;
    self->f58 = 0;
    self->f5C = 0;
    v3_init(&zero, 0.0f, 0.0f, 0.0f);
    self->f64 = zero;
    self->f70 = 0;
    FUN_00188fd0(self, FUN_00188fc8(self) | ((s64)0x8000 << 18));
    FUN_00188fd0(self, FUN_00188fc8(self) | 0x04000000);
    return self;
}
