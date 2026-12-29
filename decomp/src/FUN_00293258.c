/* Construtor derivado de FUN_0027e0d8: efeito com som no ator; marca o ator convertido
 * por dynamic_cast (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VT0__FUN_0028d618 {
    s16 off;
    s16 pad;
    void *ti;
} VT0__FUN_0028d618;

typedef struct Target__FUN_0028d618 {
    char pad0[0xC8];
    s32 fC8;
} Target__FUN_0028d618;

typedef struct Obj__FUN_0028d618 {
    char *name;
    s32 f4;
    u32 flags;
    s32 fC;
    const void *vt;
    f32 f14;
    s32 f18;
    s32 sound;
} Obj__FUN_0028d618;

extern char D_003BED68[];
extern char D_003E47B8[];
extern char D_003E47F8[];
extern void ProjectileEffect_construct(Obj__FUN_0028d618 *self, char *actor, s32 a2);
extern s32 FUN_001367a0(char *actor, s32 a, s32 b, s32 c, s32 d, s32 e, s32 g, s32 h, f32 x, f32 y, f32 z);
extern s64 actor_get_flags(void *o);
extern void FUN_00188fd0(void *o, s64 flags);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a43f8(void *, char *, f32);
extern Target__FUN_0028d618 *lib_dynamic_cast(void *, void *, s32, void *, void *, void *);
extern void ActorProjectile_type(void);
extern void GameObject_type(void);

static inline Target__FUN_0028d618 *dcast(char *p)
{
    VT0__FUN_0028d618 *vt;

    if (p) {
        vt = *(VT0__FUN_0028d618 **)p;
        return lib_dynamic_cast(vt->ti, (void *)ActorProjectile_type, 1, p + vt->off, (void *)GameObject_type, p);
    }
    return 0;
}

Obj__FUN_0028d618 *BullseyeEffect_construct(Obj__FUN_0028d618 *self, char *actor, s32 a2)
{
    ProjectileEffect_construct(self, actor, a2);
    self->f14 = 1.0f;
    self->vt = D_003BED68;
    
    FUN_001367a0(actor, -1, 3, 500, 92, 16, 168, 60, 0.150000006f, 2.0f, 0.300000012f);
    self->flags |= 0x10;
    FUN_00188fd0(actor, actor_get_flags(actor) | ((s64)0x8000 << 20));
    self->sound = FUN_001a43f8(lump_get_entry(D_003E47B8, D_003E47F8, 1), self->name, 1.0f);
    dcast(actor)->fC8 = 1;
    return self;
}
