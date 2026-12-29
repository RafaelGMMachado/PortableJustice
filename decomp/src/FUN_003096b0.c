/* FUN_003096b0: construtor derivado de FUN_002c0190 (Vec3 por valor): componente em +0x488, liga flags e sorteia +0x52C. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct { f32 x, y, z; } Vec3;

typedef struct {
    s16 d;
    s16 i;
    void *f;
} VE;

typedef struct {
    VE *vtbl;
} Comp;

typedef struct {
    char *vtbl;           /* 0x000 */
    char pad004[0x484];
    Comp comp;            /* 0x488 */
    char pad48C[0x10];
    s32 f49C;             /* 0x49C */
    s32 f4A0;             /* 0x4A0 */
    char f4A4[0x44];      /* 0x4A4 */
    char f4E8[0x44];      /* 0x4E8 */
    s32 f52C;             /* 0x52C */
} Obj;

typedef struct {
    u32 seed;
} Rand;

typedef u8 (*GetFn)(void *);
typedef void (*SetFn)(void *, u8);

extern char D_003C5D08[];
extern char D_003EA360[];
extern char D_003EA370[];
extern char D_003EA388[];
extern Rand D_003F7278;

extern void ScriptActor_construct(Obj *self, void *owner, Vec3 *pos, s16 a, s32 arg5);
extern void StandardSlave_construct(Comp *c);
extern void FUN_001a5ad0(char *dst, char *group, char *name);
extern s64 actor_get_flags(Obj *self);
extern void FUN_00188fd0(Obj *self, s64 flags);

static inline void comp_enable(Comp *c)
{
    VE *set = &c->vtbl[3];
    char *self = (char *)c + set->d;
    VE *get = &c->vtbl[4];

    ((SetFn)set->f)(self, ((GetFn)get->f)((char *)c + get->d) | 1);
}

Obj *boss_WMLeaderCritter_construct(Obj *self, void *owner, BYREF_PARAM(Vec3, pos), s16 a, s32 arg5)
{ BYREF_LOCAL(Vec3, pos)
    char *group;

    ScriptActor_construct(self, owner, &pos, a, arg5);
    self->vtbl = D_003C5D08;
    StandardSlave_construct(&self->comp);
    self->f49C = 0;
    self->f4A0 = 0;
    group = D_003EA360;
    FUN_001a5ad0(self->f4A4, group, D_003EA370);
    FUN_001a5ad0(self->f4E8, group, D_003EA388);
    comp_enable(&self->comp);
    FUN_00188fd0(self, actor_get_flags(self) & ~(s64)0x200000000);
    FUN_00188fd0(self, actor_get_flags(self) | (s64)0x1000000000);
    FUN_00188fd0(self, actor_get_flags(self) | (s64)0x80000000000);
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    self->f52C = (s32)((D_003F7278.seed >> 16) % 100) < 50;
    return self;
}
