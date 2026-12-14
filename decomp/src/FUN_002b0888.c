/* FUN_002b0888: construtor (base FUN_002c0018) que le tempos (em quadros de 60 Hz) de uma configuracao. */
#include "../include/common.h"

typedef struct {
    f32 x, y, z;
} V3;

typedef struct {
    void *vtbl;             /* 0x00 */
    char pad4[0x94];
    s32 f98;                /* 0x98 */
    s32 f9C;                /* 0x9C */
    s32 fA0;
    s32 fA4;
    s32 fA8;
    s32 fAC;
    s32 fB0;
    s32 fB4;
} Obj;

typedef struct Cfg Cfg;

extern void FUN_002c0018(Obj *self, void *owner, V3 *pos, Cfg *cfg);
extern void FUN_00188ea8(Obj *self, s16 kind);
extern void FUN_00181ce8(Obj *self);
extern s64 FUN_00188fc8(Obj *self);
extern s32 FUN_00188fd0(Obj *self, volatile u64 flags);
extern f32 FUN_00185458(Cfg *cfg, char *key, s32 def);
extern s32 FUN_00185330(Cfg *cfg, char *key, s32 def);
extern void FUN_00176ec0(char *name);
extern char D_003C0D68[];
extern char D_003F99A0[];
extern char D_003F99A8[];
extern char D_003F99B0[];
extern char D_003E59F8[];
extern char D_003E5A08[];

Obj *FUN_002b0888(Obj *self, void *owner, s16 kind, V3 pos, Cfg *cfg) {
    FUN_002c0018(self, owner, &pos, cfg);
    self->vtbl = D_003C0D68;
    self->f98 = 1;
    self->f9C = 1;
    self->fB0 = -1;
    self->fB4 = 0;
    FUN_00188ea8(self, kind);
    FUN_00181ce8(self);
    FUN_00188fd0(self, FUN_00188fc8(self) | (((u64)0x8000 << 22) | 0x200));
    self->fA4 = (s32)(FUN_00185458(cfg, D_003F99A0, 0) * 60.0f);
    self->fA8 = (s32)(FUN_00185458(cfg, D_003F99A8, 0) * 60.0f);
    self->f9C = FUN_00185330(cfg, D_003F99B0, 0) != 0;
    self->fAC = (s32)(FUN_00185458(cfg, D_003E59F8, 0) * 60.0f);
    if (self->f9C) {
        self->fA0 = self->fA4;
    } else {
        self->fA0 = self->fA8;
    }
    FUN_00176ec0(D_003E5A08);
    return self;
}
