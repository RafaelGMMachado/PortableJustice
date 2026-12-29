#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

typedef struct Handle {
    void *p;
} Handle;

typedef struct Obj {
    void *vt;
    char pad4[0x94];
    s32 f98;
    void *f9C;
    Handle fA0;
    s32 fA4;
    s32 fA8;
} Obj;

extern char D_003C0BF8[];
extern char D_003F99B8[];
extern char D_003E5A48[];
extern void *ModelEffectActor_construct(Obj *, s32, Vec3 *, void *);
extern void handle_set(Handle *, void *);
extern s64 actor_get_flags(Obj *);
extern void FUN_00188fd0(Obj *, u64);
extern void FUN_00181ce8(Obj *);
extern void *FUN_00185588(void *, char *, s32);
extern void lump_get(char *);

static inline void HandleInit(Handle *h, void *src)
{
    h->p = 0;
    handle_set(h, src);
}

Obj *KryptoLaserTrap_construct(Obj *self, s32 a1, s32 a2, Vec3 *pos, void *env)
{
    Vec3 t = *pos;

    ModelEffectActor_construct(self, a1, &t, env);
    self->vt = D_003C0BF8;
    self->f98 = 1;
    HandleInit(&self->fA0, 0);
    self->fA4 = -1;
    self->fA8 = 0;
    FUN_00188fd0(self, actor_get_flags(self) | ((s64)0x2000002000));
    FUN_00181ce8(self);
    self->f9C = FUN_00185588(env, D_003F99B8, 0);
    lump_get(D_003E5A48);
    return self;
}
