#include "../include/function_names.h"
#include "../include/common.h"

typedef struct In28a328 {
    char pad[8];
    f32 f8;
} In28a328;

typedef struct O28a328 {
    char pad[4];
    In28a328 *p4;
} O28a328;

extern void FUN_0011dd38(s32, f32, s32, s32, s32, s32, s32);
extern void FUN_00163408(f32, f32, s32, s32, s32, s32, s32, s32, s32);

void SpaceLaserTurretParticleEffect_v6(O28a328 *self, s32 a1, s32 a2, s32 a3, s32 a4) {
    FUN_0011dd38(a2, 0.0f, 0x3C, 0, 0xFF, 0x64, 0x78);
    FUN_00163408(self->p4->f8, self->p4->f8, a2, a1, 0, 0, a3, a4, 0);
}
