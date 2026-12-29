#include "../include/common.h"

/* Escreve as constantes de cor na memória de dados da VU1 e recalcula as oito componentes da luz. */
#define VU1F(a) ((f32 *)(__PTRDIFF_TYPE__)(a))

typedef struct Light {
    char p0[0x24];
    u8 out[8];      /* 0x24 */
    u8 in[8];       /* 0x2C */
    s32 bias;       /* 0x34 */
} Light;

extern void FUN_00172898(void);

asm(".extern D_003F7B04, 4");
asm(".extern D_003F7B10, 4");
extern Light D_00576068;
extern s32 D_003F7B04;
extern f32 D_003F7B10;
extern f32 D_006BC8F8[];

#define CLAMP(i) { s32 x = (s32)(k * D_00576068.in[i]); t = x; if (x >= 256) t = 255; if (t < 0) t = 0; D_00576068.out[i] = t; }
void FUN_00172dc8(void) {
    f32 k, b;
    s32 t;
    f32 *p, *q;

    FUN_00172898();
    b = (f32)(D_00576068.bias + 0x800000);
    p = VU1F(0x1100FFC0);
    q = VU1F(0x1100FFD0);
    p[0] = b;
    p[1] = b;
    p[2] = b;
    p[3] = 8388736.0f;
    q[0] = 8388608.0f;
    q[1] = 8388608.0f;
    q[2] = 8388608.0f;
    q[3] = 8388608.0f;
    *VU1F(0x1100FFAC) = D_006BC8F8[0] * 0.25f;
    k = D_003F7B10;
    if (D_003F7B04 != 0) {
        k = 1.0f;
    }
    CLAMP(0);
    CLAMP(1);
    CLAMP(2);
    CLAMP(3);
    CLAMP(4);
    CLAMP(5);
    CLAMP(6);
    CLAMP(7);
    FUN_00172898();
}
