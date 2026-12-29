/* Primeiro jogador com controle que passa em FUN_00181650: devolve se o ator dele tem a flag
   0x10000000. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Player {
    char pad0[0x6C];
    void *actor; /* 0x6C */
    char pad70[0x48];
} Player; /* 0xB8 */

extern s32 D_003FABCC;
extern struct { s32 id[2]; } D_003FABE0; /* jogadores com controle */
extern Player D_006C2D60[];
extern s32 player_is_present(s32 player);
extern s64 actor_get_flags(void *object);

s32 FUN_001c96c0(void)
{
    s32 i;

    for (i = 0; i < D_003FABCC; i++) {
        s32 *p = &D_003FABE0.id[i];
        if (player_is_present(*p) != 0) {
            s32 r = 0;
            if (actor_get_flags(D_006C2D60[*p].actor) & 0x10000000)
                r = 1;
            return r;
        }
    }
    return 0;
}
