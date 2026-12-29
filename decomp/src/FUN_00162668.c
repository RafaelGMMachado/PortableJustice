#include "../include/function_names.h"
#include "../include/common.h"

struct R { char p[0x6C]; void *obj; char q[0x48]; };
extern struct R D_006C2D60[];
extern s32 D_003F85F8, D_003FABD0, D_003FABD4, D_003FABC8, D_003FABCC, D_003FABF4;
extern s32 D_003FABE0[2], D_003FABE8[2], D_003FABD8[2];
extern s64 actor_get_flags(void *);
extern s32 FUN_001ccca8(s32), player_is_present(s32);

/* Refaz as listas de jogadores: ativos, sem o campo 0x70 e os da FUN_00181650. */
void players_refresh_lists(void)
{
    s32 i;
    D_003FABD4 = D_003FABD0;
    D_003FABC8 = -1;
    D_003FABCC = 0;
    D_003FABF4 = 0;
    D_003FABD0 = 0;
    for (i = 0; i < D_003F85F8; i++) {
        if (D_006C2D60[i].obj && !(actor_get_flags(D_006C2D60[i].obj) & 0x800000)) {
            D_003FABE0[D_003FABCC++] = i;
            if (!FUN_001ccca8(i))
                D_003FABE8[D_003FABF4++] = i;
            if (player_is_present(i)) {
                D_003FABD8[D_003FABD0++] = i;
                if (D_003FABC8 == -1)
                    D_003FABC8 = i;
            }
        }
    }
}
