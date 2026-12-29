/* FUN_0018a308: atualiza a vibracao dos dois controles. O indice vai como argumento de FUN_00181650, que o ignora. */
#include "../include/function_names.h"
#include "../include/common.h"

extern s8 D_003F7D52;
extern s32 D_003FAF8C;
extern s32 frame_steps_due(void);
extern s32 player_is_present(s32 i);
extern void pad_vibrate(s32 pad, s32 value);

void pad_vibration_update(void)
{
    s32 i;
    s32 v;

    if (--D_003FAF8C < 0) {
        D_003FAF8C = 0;
    }
    v = frame_steps_due();
    for (i = 0; i < 2; i++) {
        if (!D_003F7D52 || player_is_present(i)) {
            pad_vibrate(i, v);
        }
    }
}
