#include "../include/common.h"

/* Construtor derivado de FUN_00188550 com tres membros (hipotese). */
struct V3__FUN_002689e0 {
    f32 x, y, z;
};
struct Sub__FUN_002689e0 {
    char *vt;
    s32 f4;
    s32 f8;
};
struct Obj__FUN_002689e0 {
    char *vt;
    char p4[0x1AC];
    struct Sub__FUN_002689e0 sub;
    char p1bc[4];
};
extern char D_003BC118[];
extern char D_003BC7D8[];
extern void FUN_00188550(struct Obj__FUN_002689e0 *self, s32 a, struct V3__FUN_002689e0 *pos);
extern void FUN_002bf228(void *m);
extern void FUN_002bf378(void *m);
extern void FUN_003941f0(struct Sub__FUN_002689e0 *m);
extern void FUN_002bf958(void *m);
extern s64 FUN_00188fc8(void *o);
extern void FUN_00188fd0(void *o, s64 flags);
extern void FUN_00188f60(void *o, s32 v);
extern void FUN_00258288(void *o);
extern void FUN_00181df0(void *o);

struct Obj__FUN_002689e0 *FUN_002689e0(struct Obj__FUN_002689e0 *self, s32 a, struct V3__FUN_002689e0 pos)
{
    struct Sub__FUN_002689e0 *sub = &self->sub;

    FUN_00188550(self, a, &pos);
    self->vt = D_003BC118;
    FUN_002bf228((char *)self + 0x58);
    FUN_002bf378((char *)self + 0x180);
    FUN_003941f0(sub);
    self->sub.vt = D_003BC7D8;
    sub->f4 = 0;
    sub->f8 = 0;
    FUN_002bf958((char *)self + 0x1BC);
    FUN_00188fd0(self, FUN_00188fc8(self) | 0x1000);
    FUN_00188f60(self, 2);
    FUN_00258288(self);
    FUN_00181df0(self);
    return self;
}
