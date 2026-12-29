/* FUN_001020a8: reinicia o contador do jogador ativo ou, com 2 jogadores, mostra o aviso. Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned short u16; typedef int s32;

typedef struct Player { char pad0[0x7A]; u16 timer; char pad7C[0x3C]; } Player;

asm(".extern D_003FABCC, 4");
extern s8 D_003F7D52;
asm(".extern D_003F7D52, 16");
extern s32 D_003F85FC;
extern s32 D_003FABCC;
extern Player D_006C2D60[];
static inline Player *get(s32 i) { return &D_006C2D60[i]; }
extern char D_003F6D30[];

extern s32 player_is_present(s32);
extern void *FUN_001aea70(char *);
extern s32 FUN_00181690(s32);
extern void FUN_00167ef8(void *, s32, s32, s32);

s32 FUN_001020a8(void) {
    if (D_003F7D52 != 0 && D_003F85FC != -1) {
        if (get(D_003F85FC)->timer != 0 && D_003FABCC >= 2) {
            if (player_is_present(D_003F85FC)) {
                FUN_00167ef8(FUN_001aea70(D_003F6D30), 180, FUN_00181690(0), 0);
            }
            return 1;
        }
        get(D_003F85FC)->timer = 600;
    }
    return 0;
}
