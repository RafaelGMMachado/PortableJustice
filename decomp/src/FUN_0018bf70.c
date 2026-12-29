/* FUN_0018bf70: tick por quadro: avanca um contador de 16 bits e envelhece 16 entradas; libera a que passar de 31 ticks. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F7E90, 1");
asm(".extern D_003F7EA4, 4");

typedef struct {
    char data[0x1030];
    void *handle; /* 0x1030 */
    s32 age;      /* 0x1034 */
} Entry; /* 0x1038 */

extern s8 D_003F7E90;
extern s8 D_003F7D90;
extern s32 D_003F7EA4;
extern s16 D_003FAFA8;
extern Entry D_005ECC60;
extern Entry D_005F4558[];

extern s32 game_is_paused(void);
extern s32 FUN_0018bcd8(Entry *e);
extern void FUN_0018e2d0(void);
extern void FUN_0018c1b0(void);
extern void FUN_0018ae58(void *handle);

void task_updateParticles(void)
{
    s32 n;
    s32 i;

    if (D_003F7E90 != 0 || D_003F7D90 == 0 || game_is_paused() != 0) {
        return;
    }
    D_003F7EA4 = 0;
    for (n = 1; n != 0; n--) {
        if (++D_003FAFA8 == -0x8000) {
            D_003FAFA8 = 0;
            FUN_0018c1b0();
        }
        FUN_0018e2d0();
        FUN_0018bcd8(&D_005ECC60);
        for (i = 0; i < 16; i++) {
            if (D_005F4558[i].handle != 0) {
                s32 busy = FUN_0018bcd8(&D_005F4558[i]);

                if (D_005F4558[i].age >= 0) {
                    if (busy == 0) {
                        if (D_005F4558[i].age++ >= 0x1F) {
                            FUN_0018ae58(D_005F4558[i].handle);
                        }
                    } else {
                        D_005F4558[i].age = 0;
                    }
                }
            }
        }
    }
}
