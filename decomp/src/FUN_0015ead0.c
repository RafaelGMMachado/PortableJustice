/* FUN_0015ead0: guarda o maior tremor pedido e, se o efeito for para todos (arg0 == 0), vibra o controle
 * de cada jogador vivo. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Hero {
    char pad00[0x0C];
    f32 health;      /* 0x0C */
    char pad10[0x5C];
    s32 actor;       /* 0x6C */
    char pad70[0x48];
} Hero;

extern s32 D_003F786C;
extern f32 D_003FAC08;
extern s32 D_003FABF4;
extern s32 D_003FABE8[2];
extern Hero D_006C2D60[];

extern s32 FUN_00119690(void);
extern signed char player_pad_index(s32 i);
extern void FUN_00189ff8(s32 i, f32 t, f32 v);

void FUN_0015ead0(s32 arg0, f32 v)
{
    s32 i;

    if (D_003F786C != 0)
        return;
    if (FUN_00119690() != 0)
        return;
    if (v > 15.0f)
        v = 15.0f;
    if (D_003FAC08 < v)
        D_003FAC08 = v;
    if (arg0 != 0)
        return;
    for (i = 0; i < D_003FABF4; i++) {
        s32 idx = D_003FABE8[i];
        if (D_006C2D60[idx].actor != 0 && D_006C2D60[idx].health > 0.0f) {
            FUN_00189ff8(player_pad_index(idx), v * 3.0f / 60.0f, 1.0f);
        }
    }
}
