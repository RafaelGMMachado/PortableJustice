/* FUN_00143570: monta a matriz: identidade, translacao, rotacoes em z/y/x e escala. Nomes sao hipoteses. */
#include "../include/ee_abi.h"
typedef short s16; typedef int s32; typedef float f32;
typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mtx Mtx;

extern void FUN_00140fb0(Mtx *);
extern void FUN_00142168(Mtx *, f32, f32, f32);
extern void FUN_00141bf0(Mtx *, s32, s16);
extern void FUN_00142318(Mtx *, f32);

void FUN_00143570(Mtx *m, BYREF_PARAM(V3, pos), s16 yaw, s16 pitch, s16 roll, f32 scale)
{ BYREF_LOCAL(V3, pos)
    FUN_00140fb0(m);
    FUN_00142168(m, pos.x, pos.y, pos.z);
    FUN_00141bf0(m, 2, yaw + 0x4000);
    FUN_00141bf0(m, 1, pitch);
    FUN_00141bf0(m, 0, roll);
    FUN_00142318(m, scale);
}
