#include "../include/function_names.h"
#include "../include/common.h"

/* Construtor derivado de FUN_0027e0d8 que configura um efeito no ator (hipotese). */
struct Sub__FUN_002901e0 {
    char p0[0xC];
    f32 fC;
};
struct Obj__FUN_002901e0 {
    s32 f0;
    struct Sub__FUN_002901e0 *f4;
    u32 flags;
    s32 fC;
    char *vt;
};
extern char D_003BEEE8[];
extern void ProjectileEffect_construct(struct Obj__FUN_002901e0 *self, void *actor, s32 extra);
extern void *FUN_001367a0(void *actor, s32 a, s32 b, s32 c, s32 d, s32 e, s32 g, s32 h, f32 x, f32 y, f32 z);
extern s64 actor_get_flags(void *o);
extern void FUN_00188fd0(void *o, s64 flags);

struct Obj__FUN_002901e0 *BatarangEffect_construct(struct Obj__FUN_002901e0 *self, void *actor, s32 extra)
{
    ProjectileEffect_construct(self, actor, extra);
    self->vt = D_003BEEE8;
    FUN_001367a0(actor, -1, 3, 0x1F4, 0, 0, 0, 0x28, 0.15f, 6.0f, 1.0f);
    self->flags |= 0x14;
    self->f4->fC = 35.0f;
    FUN_00188fd0(actor, actor_get_flags(actor) | ((s64)0x8000 << 20));
    return self;
}
