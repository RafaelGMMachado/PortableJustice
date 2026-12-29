/* FUN_00110150: acumula, por jogador humano, o tempo de uso do analogico em um contador u16 por personagem.
 * D_003FABF0 = numero de jogadores humanos (1 ou 2). */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F6E10, 4");

typedef struct {
    char pad0[0x20];
    f32 stick; /* 0x20 */
} Pad;

extern s32 D_003F6E10;
extern s32 D_003FA934;
extern s32 D_003FA938;
extern s32 D_003FA940[2]; /* o tamanho importa: <=8 bytes vira small data (la em uma instrucao) */
extern s32 D_003FA94C;
extern s32 D_003FABF0;
extern u16 D_004C0020[][4];

extern s32 FUN_00119690(void);
extern void FUN_0032fcb8(s32 a);
extern Pad *pad_input(s32 player);
extern signed char player_pad_index(s32 i);

static inline f32 absf(f32 x)
{
    f32 r;
#ifdef __mips__
    asm("abs.s %0,%0" : "=f"(r) : "0"(x));
#else
    r = __builtin_fabsf(x);
#endif
    return r;
}

void task_characterSelectRunTask(void)
{
    s32 i;

    if (D_003FA934 == 0) {
        return;
    }
    if (FUN_00119690() == 0 && D_003FA938 == 0) {
        FUN_0032fcb8(1);
        D_003FA938 = 1;
    }
    if (D_003FABF0 == 1) {
        if (D_003FA940[D_003FA94C] < (D_003F6E10 >> 1)) {
            f32 v = pad_input(0)->stick;

            if (absf(v) > 0.04f) {
                D_004C0020[D_003FA94C][D_003FA940[D_003FA94C]] += (s32)(v * 600.0f);
            }
        }
    } else {
        for (i = 0; i < 2; i++) {
            if (D_003FA940[i] < (D_003F6E10 >> 1)) {
                f32 v = pad_input(player_pad_index(i))->stick;

                if (absf(v) > 0.04f) {
                    D_004C0020[i][D_003FA940[i]] += (s32)(v * 600.0f);
                }
            }
        }
    }
}
