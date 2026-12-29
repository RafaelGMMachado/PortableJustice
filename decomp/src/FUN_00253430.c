#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Obj {
    void *vtbl;             /* 0x00 */
    char pad4[0x38 - 4];
    f32 x;                  /* 0x38 */
    f32 y;                  /* 0x3C */
    char pad40[0x60 - 0x40];
    char comp[0x90 - 0x60]; /* 0x60 */
    s32 f90;                /* 0x90 */
    f32 f94;                /* 0x94 */
    f32 z;                  /* 0x98 */
    s32 f9C;
    s32 fA0;                /* 0xA0 */
} Obj;

extern Obj *GameObject_construct_00188550(Obj *self, void *name, BYREF(V3) pos, s32 a3);
extern void StandardModel_construct_002bf378(void *c);
extern void FUN_00258288(Obj *self);
extern void FUN_00181ce8(Obj *self);
extern s64 actor_get_flags(Obj *self);
extern void FUN_00188fd0(Obj *self, s64 flags);
extern f32 FUN_001b5610(s32 world, V3 *pos, f32 radius);
extern void GameObject_v2(Obj *self, V3 *pos);
extern void FUN_002539c0(Obj *self, s32 r);
extern char D_003BBCC0[];
extern s32 D_003F7368;
extern s32 D_003FAA60;
extern struct { u32 seed; } D_003F7280;

static inline void base_ctor(Obj *self, void *name, V3 pos)
{
    GameObject_construct_00188550(self, name, BYREF_ARG(pos), 0);
    self->vtbl = D_003BBCC0;
    StandardModel_construct_002bf378(self->comp);
}

static inline u32 rnd(void)
{
    D_003F7280.seed = D_003F7280.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7280.seed >> 16;
}

Obj *ActionProp_construct(Obj *self, void *name, BYREF_PARAM(V3, pos))
{ BYREF_LOCAL(V3, pos)
    f32 h;
    f32 z;
    V3 p;

    GameObject_construct_00188550(self, name, BYREF_ARG(pos), 0);
    self->vtbl = D_003BBCC0;
    StandardModel_construct_002bf378(self->comp);
    FUN_00188fd0(self, actor_get_flags(self) | 0x200);
    FUN_00258288(self);
    FUN_00181ce8(self);
    h = FUN_001b5610(D_003F7368, &pos, 6.0f);
    if (D_003FAA60 & 0x400) {
        self->z = self->f94 = pos.z + 24.0f;
    } else if (__builtin_fabsf(h - pos.z) > 240.0f) {
        self->z = self->f94 = pos.z + 36.0f;
    } else {
        self->z = self->f94 = h + 36.0f;
    }
    p.x = self->x;
    p.y = self->y;
    p.z = self->z;
    GameObject_v2(self, &p);
    FUN_002539c0(self, rnd());
    self->f90 = 0;
    self->fA0 = 0;
    return self;
}
