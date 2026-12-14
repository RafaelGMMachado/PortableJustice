asm(".extern D_003F7B04, 4");
asm(".extern D_003F7B08, 4");
asm(".extern D_003F7AFC, 4");
asm(".extern D_003F7B0C, 4");
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

struct Cfg {
    char p0[0xC];
    V3 vC;          /* 0x0C */
    V3 v18;         /* 0x18 */
    u8 b24;         /* 0x24 */
    u8 b25;
    u8 b26;
    u8 b27;
    u8 b28;         /* 0x28 */
    u8 b29;
    u8 b2A;
    u8 b2B;
    char p2C[4];
    u8 b30;         /* 0x30 */
    u8 b31;
    u8 b32;
};

extern struct Cfg D_00576068;
extern u16 D_003FADB8, D_003FADBA, D_003FADBC, D_003FADBE;
extern s16 D_003FADC0, D_003FADC2, D_003FADC4, D_003FADC6;
extern s16 D_003FADC8, D_003FADCA, D_003FADCC, D_003FADCE;
extern f32 D_003FADD0, D_003FADD4, D_003FADD8;
extern s32 D_003F7B04, D_003F7B08, D_003F7AFC, D_003F7B0C;
extern V3 D_005760D8, D_005760E8;

void FUN_00172898(void)
{
    struct Cfg *c = &D_00576068;
    s16 a = c->b27;   /* alfa comum às cores 2 e 3 */

    D_003FADB8 = c->b28;
    D_003FADBA = c->b29;
    D_003FADBC = c->b2A;
    D_003FADBE = c->b2B;
    D_003FADC0 = c->b24;
    D_003FADC2 = c->b25;
    D_003FADC4 = c->b26;
    D_003FADC6 = a;
    D_003FADD8 = 1.0f;
    D_003FADC8 = (s16)(c->b30 * 0.8f);
    D_003FADCA = (s16)(c->b31 * 0.8f);
    D_003FADCC = (s16)(c->b32 * 0.8f);
    D_003FADCE = a;
    D_003FADD4 = 1.0f;
    D_003FADD0 = 1.0f;
    if (D_003F7B04 >= 10)
        D_003F7B04 -= 10;
    D_003F7B08 = 0;
    D_003F7AFC = 0;
    D_003F7B0C = 0;
    D_005760D8 = c->vC;
    D_005760E8 = c->v18;
}
