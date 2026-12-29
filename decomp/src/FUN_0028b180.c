/* NormalArrowEffect: construtor derivado de FUN_0027e0d8 (efeito com som no ator); marca o ator
 * convertido por dynamic_cast. Nomes sao hipoteses. */
#include "../include/function_names.h"
asm(".extern D_003F9800, 4");
#include "../include/common.h"

typedef struct TypeInfo {
    s16 off;
    s16 pad;
    void *ti;
} TypeInfo;

typedef struct Target {
    char pad0[0xC8];
    s32 fC8;
} Target;

typedef struct Effect {
    char *actor;    /* 0x00 */
    s32 f4;
    u32 flags;      /* 0x08 */
    s32 fC;
    const void *vt; /* 0x10 */
    s32 sound;      /* 0x14 */
} Effect;

extern char D_003BF128[];
extern char D_003E4608[];
extern char *D_003F9800;
extern void ProjectileEffect_construct(Effect *self, char *actor, s32 a2);
extern s32 FUN_001367a0(char *actor, s32 a, s32 b, s32 c, s32 d, s32 e, s32 g, s32 h, f32 x, f32 y, f32 z);
extern s64 actor_get_flags(void *o);
extern void FUN_00188fd0(void *o, s64 flags);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a43f8(void *, char *, f32);
extern Target *lib_dynamic_cast(void *, void *, s32, void *, void *, void *);
extern void ActorProjectile_type(void);
extern void GameObject_type(void);

static inline Target *dcast(char *p)
{
    TypeInfo *vt;

    if (p) {
        vt = *(TypeInfo **)p;
        return lib_dynamic_cast(vt->ti, (void *)ActorProjectile_type, 1, p + vt->off, (void *)GameObject_type, p);
    }
    return 0;
}

Effect *NormalArrowEffect_construct(Effect *self, char *actor, s32 a2)
{
    ProjectileEffect_construct(self, actor, a2);
    self->vt = D_003BF128;
    self->sound = -1;
    FUN_001367a0(actor, -1, 3, 500, 70, 255, 40, 60, 0.15f, 2.0f, 0.1f);
    self->flags |= 0x19;
    FUN_00188fd0(actor, actor_get_flags(actor) | ((s64)0x8000 << 20));
    self->sound = FUN_001a43f8(lump_get_entry(D_003E4608, D_003F9800, 1), actor, 1.0f);
    dcast(actor)->fC8 = 1;
    return self;
}
