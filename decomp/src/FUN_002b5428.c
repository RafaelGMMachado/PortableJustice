#include "../include/function_names.h"
typedef int s32; typedef float f32;
typedef int s64 __attribute__((mode(DI)));

struct V3 { f32 x, y, z; };
struct Obj {
    char *vt;
    char pad4[0x54];
    char sub[1];
};
extern char D_003F9900[];
extern char D_003BFED8[];
extern struct Obj *GameObject_construct_00188550(struct Obj *, char *, struct V3 *, s32);
extern void StandardEffects_construct_002bf958(void *);
extern s64 actor_get_flags(struct Obj *);
extern void FUN_00188fd0(struct Obj *, s64);
extern void FUN_00181ce8(struct Obj *);

struct Obj *SecretObjectShhhhh_construct(struct Obj *self, struct V3 *v)
{
    struct V3 t = *v;

    GameObject_construct_00188550(self, D_003F9900, &t, 0);
    self->vt = D_003BFED8;
    StandardEffects_construct_002bf958(self->sub);
    FUN_00188fd0(self, actor_get_flags(self) | ((s64)0x8010 << 22 | 0x200));
    FUN_00181ce8(self);
    return self;
}
