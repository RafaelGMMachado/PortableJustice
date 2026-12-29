/* Tarefa do menu principal, um quadro: cartao de memoria, videos de abertura, carga e espera por botao.
 * Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Name9 { char c[9]; } Name9;
typedef struct Pad { s32 f0; s32 connected; s32 f8, fC; u32 buttons; } Pad;

extern s8 D_003F8534, D_003F798C, D_003FBF4A;
extern s32 D_003FAB28, D_003FAB2C, D_003FAB38, D_003FAB3C, D_003FAB44, D_003FAB4C, D_003FAB50, D_003FAB54, D_003FAB5C;
extern s32 D_003F7600;
extern u32 D_003F7E04;
extern f32 D_003F7F7C, D_003F7F80;
extern char *D_003A54C8[];
extern char D_003CBCD8[];
extern Name9 D_003CBCA8[], D_00572870[];

extern s32 frontend_check_card(void);
extern s32 card_command(s32, s32 *, s32);
extern void FUN_00150210(void);
extern s32 FUN_00119698(void);
extern void FUN_001196a0(void);
extern s32 FUN_00119690(void);
extern void FUN_00119268(char *, s32, char *, s32);
extern void FUN_001193e8(f32);
extern void FUN_0032fcb8(s32);
extern void FUN_00176d30(void);
extern void lump_get(char *);
extern void FUN_00176d40(void);
extern s32 FUN_0019be28(void);
extern void menu_movie_play(Name9 *);
extern void FUN_00161d90(void);
extern void FUN_00161cf0(void);
extern void FUN_001a1278(void);
extern void menu_movie_set_volume(f32);
extern void FUN_00166348(f32);
extern s32 menu_movie_is_playing(void);
extern void FUN_0031c638(void);
extern s32 FUN_0019a250(void);
extern s32 FUN_0014feb8(void);
extern Pad *pad_input(s32);
extern void FUN_003303e8(s32);
extern void FUN_0031c5d8(s32);
extern void FUN_0011afd0(void);
extern void FUN_0014fe68(void);
extern void sceGsSyncPath(s32, s32);

void task_frontendRunTask(void)
{
    D_003F8534 = 0;
    if (D_003FAB44) {
        if (frontend_check_card()) {
            if (!card_command(0x17, 0, 0) && D_003FBF4A)
                FUN_00150210();
            D_003FAB44 = 0;
        }
        return;
    }
    if (D_003FAB28) {
        if (FUN_00119698()) {
            D_003FAB28 = 0;
            FUN_001196a0();
        } else if (!FUN_00119690() && D_003FAB54 < 0) {
            if (D_003FAB4C == D_003FAB50) {
                D_003FAB28 = 0;
            } else {
                FUN_00119268(D_003A54C8[D_003FAB4C++], 1, 0, 0x800);
                FUN_001193e8(0.8f);
                D_003FAB54 = 2;
            }
        }
        D_003FAB54--;
        return;
    }
    if (D_003FAB2C) {
        D_003F798C = 0;
        FUN_0032fcb8(0);
        FUN_00176d30();
        lump_get(D_003CBCD8);
        FUN_00176d40();
        if (FUN_0019be28())
            D_00572870[0] = D_003CBCA8[0];
        menu_movie_play(D_00572870);
        if (D_003F7600) {
            FUN_00161d90();
            D_003F7600 = 0;
        } else {
            FUN_00161cf0();
            FUN_001a1278();
            menu_movie_set_volume(D_003F7F80);
            FUN_00166348(D_003F7F7C);
        }
        D_003F8534 = 0;
        D_003FAB2C = 0;
    }
    if (menu_movie_is_playing()) {
        FUN_0031c638();
        if (!FUN_0019a250()) {
            if (!FUN_0014feb8() && D_003FAB3C) {
                if (pad_input(0)->connected) {
                    if (++D_003FAB5C == 0x1519) {
                        D_003FAB38 = 1;
                        FUN_003303e8(-1);
                    }
                }
                if (D_003FAB3C) {
                    s32 i;

                    for (i = 0; i < 2; i++) {
                        if (pad_input(i)->buttons & (D_003F7E04 | 0x800))
                            D_003FAB3C = 0;
                    }
                }
            }
            FUN_0031c5d8(!FUN_0014feb8());
        }
        FUN_0011afd0();
    } else if (FUN_0014feb8()) {
        FUN_0014fe68();
    } else {
        menu_movie_play(D_00572870);
        D_003FAB5C = 0;
    }
    sceGsSyncPath(0, 0);
}
