/* Decisao de ataque de um inimigo conforme a distancia aos dois herois. Nomes sao hipoteses. */
#include "../include/common.h"

typedef struct Self {
    char pad[0x4B8];
    s32 f4B8;
    char pad4BC[0x1C];
    s32 f4D8;
    s32 f4DC;
    char pad4E0[0xE8];
    s32 f5C8;
} Self;

extern s32 D_003F736C;
extern s32 D_003F9A70;
asm(".extern D_003F736C, 4");
asm(".extern D_003F9A70, 4");

extern f32 FUN_002ca018(Self *self, s32 player);
extern s32 FUN_002c5390(Self *self);
extern void FUN_002c7120(Self *self);
extern void FUN_002c8a10(Self *self);
extern void FUN_002caaf0(Self *self, s32 v);
extern s32 FUN_002ca3d0(Self *self, s32 v);
extern void FUN_002cb3a8(Self *self, s32 v);

static inline s32 longer(s32 t, s32 limit) {
    return t > limit;
}

void FUN_002c7878(Self *self) {
    f32 d0 = FUN_002ca018(self, 0);
    f32 d1 = FUN_002ca018(self, 1);

    if (FUN_002c5390(self) <= 0 || longer(self->f4B8, 0x1E0)) {
        if ((d0 < 300.0f || d1 < 300.0f) && self->f4D8 != 0) {
            if (self->f4DC == 0) {
                self->f5C8 = 1;
                FUN_002c7120(self);
            } else {
                self->f5C8 = 1;
                FUN_002c8a10(self);
            }
        }
    } else if (d0 <= 120.0f && longer(D_003F736C - D_003F9A70, 0xB4)) {
        FUN_002caaf0(self, 3);
        if (FUN_002ca3d0(self, 0) < 0x1E) {
            D_003F9A70 = D_003F736C;
            FUN_002cb3a8(self, 0);
        }
    } else {
        FUN_002caaf0(self, 3);
    }
}
