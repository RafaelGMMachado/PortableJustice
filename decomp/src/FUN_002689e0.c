#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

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
extern void GameObject_construct_00188550(struct Obj__FUN_002689e0 *self, s32 a, struct V3__FUN_002689e0 *pos, s32 i30);
extern void AnimationOnlyBehavior_construct(void *m);
extern void StandardModel_construct_002bf378(void *m);
extern void ICreature_construct_003941f0(struct Sub__FUN_002689e0 *m);
extern void StandardEffects_construct_002bf958(void *m);
extern s64 actor_get_flags(void *o);
extern void FUN_00188fd0(void *o, s64 flags);
extern void GameObject_v20(void *o, s32 v);
extern void FUN_00258288(void *o);
extern void FUN_00181df0(void *o);

struct Obj__FUN_002689e0 *BehaviorlessTileActor_construct(struct Obj__FUN_002689e0 *self, s32 a, BYREF_PARAM(struct V3__FUN_002689e0, pos), s32 i30)
{ BYREF_LOCAL(struct V3__FUN_002689e0, pos)
    struct Sub__FUN_002689e0 *sub = &self->sub;

    GameObject_construct_00188550(self, a, &pos, i30);
    self->vt = D_003BC118;
    AnimationOnlyBehavior_construct((char *)self + 0x58);
    StandardModel_construct_002bf378((char *)self + 0x180);
    ICreature_construct_003941f0(sub);
    self->sub.vt = D_003BC7D8;
    sub->f4 = 0;
    sub->f8 = 0;
    StandardEffects_construct_002bf958((char *)self + 0x1BC);
    FUN_00188fd0(self, actor_get_flags(self) | 0x1000);
    GameObject_v20(self, 2);
    FUN_00258288(self);
    FUN_00181df0(self);
    return self;
}
