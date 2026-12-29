/* FUN_002df468: construtor de classe derivada (base FUN_002c0190). */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct {
    f32 x, y, z;
} V3;

typedef struct {
    void *vtbl;             /* 0x000 */
    char pad4[0x484];
    s32 f488;               /* 0x488 */
    s32 f48C;
    s32 f490;
    s32 pad494;
    s32 f498;
    s32 f49C;
    s32 f4A0;
    s32 f4A4;
    s32 f4A8;
    s32 f4AC;
    s32 f4B0;
    s32 pad4B4;
    s32 f4B8;
    char pad4BC[0xC];
    s32 f4C8;
    s32 f4CC;
    s32 pad4D0;
    s32 f4D4;
    s32 f4D8;
    s32 f4DC;
    V3 v4E0;                /* 0x4E0 */
    s32 f4EC;
    s32 f4F0;
    s32 f4F4;
    s32 f4F8;
    s32 f4FC;
    s32 f500;
    s32 f504;
    s32 f508;
    void *f50C;             /* 0x50C */
    s32 f510;
    V3 v514;                /* 0x514 */
    V3 v520;                /* 0x520 */
    s32 f52C;
    char pad530[0x994 - 0x530];
    s32 f994;               /* 0x994 */
    s32 pad998;
    s32 f99C;
    char s9A0[0x44];        /* 0x9A0 */
    char s9E4[0x44];        /* 0x9E4 */
} Obj;

extern void ScriptActor_construct(Obj *self, void *owner, BYREF(V3) pos, s16 kind, void *env);
extern char *FUN_001a5ad0(char *self, char *a, char *b);
extern void FUN_00181ce8(Obj *self);
extern void GameObject_v16(Obj *self, f32 t);
extern void *FUN_0017c778(s32 size);
extern void *FUN_002e11a8(void *mem);
extern s64 actor_get_flags(Obj *self);
extern s32 FUN_00188fd0(Obj *self, volatile u64 flags);
extern s32 FUN_0013bc30(Obj *self, s32 a, s32 b, s32 c);
extern char D_003C41C0[];
extern char D_003E7910[];
extern char D_003E7C58[];
extern char D_003E7C70[];

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

Obj *boss_Darkseid_construct(Obj *self, void *owner, BYREF_PARAM(V3, pos), s16 kind, void *env) { BYREF_LOCAL(V3, pos)
    ScriptActor_construct(self, owner, BYREF_ARG(pos), kind, env);
    self->vtbl = D_003C41C0;
    self->f488 = 0;
    self->f48C = 0;
    self->f490 = 0;
    self->f498 = 0;
    self->f49C = 0;
    self->f4A0 = 4;
    self->f4A4 = 1;
    self->f4A8 = 0;
    self->f4AC = 0;
    self->f4B0 = 1;
    self->f4B8 = 0;
    self->f4C8 = 0;
    self->f4CC = 0;
    self->f4D4 = 0;
    self->f4D8 = -1;
    self->f4DC = 0;
    v3_set(&self->v4E0, 0.0f, 0.0f, 0.0f);
    self->f4EC = 0;
    self->f4F0 = 0;
    self->f4F4 = 0;
    self->f4F8 = 0;
    self->f4FC = 0;
    self->f500 = -1;
    self->f504 = 0;
    self->f508 = 0;
    self->f510 = 0;
    v3_set(&self->v514, 0.0f, 0.0f, 0.0f);
    v3_set(&self->v520, 0.0f, 0.0f, 0.0f);
    self->f52C = 0;
    self->f994 = 0;
    self->f99C = 0;
    FUN_001a5ad0(self->s9A0, D_003E7910, D_003E7C58);
    FUN_001a5ad0(self->s9E4, D_003E7910, D_003E7C70);
    FUN_00181ce8(self);
    GameObject_v16(self, 1.0f);
    self->f50C = FUN_002e11a8(FUN_0017c778(0x6C));
    FUN_00188fd0(self, actor_get_flags(self) | 0x1000);
    FUN_0013bc30(self, 1, 0, 1);
    FUN_00188fd0(self, actor_get_flags(self) | 0x200000);
    return self;
}
