#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
extern int D_003F6ECC;
extern int D_003F6ED0;
extern int D_003F786C; /* in_a_menu: Em menu (1 = pausa e TODOS os submenus: boosts, equipar, power, bio, log, loja; 0 = jogando). | In a menu; 0 = gameplay; 1 = pause menu and all sub-menus (Boosts, Power, Bio, Log, Unlockables); Drops to 0 for ~3 s while switching screens */
extern int D_003F7EE8;
extern char D_003F7F10[]; /* deduzido */
extern int D_003FAC4C; /* main_pause_screen_open: Menu de pausa aberto (1 = tela de pausa; 0 = jogando, submenus, titulo) | Main pause screen open (0 in sub-menus) */
extern int D_003FAFE8;
extern char D_00575A18[];
extern char D_00667940[]; /* +0xC difficulty_checkpoint_copy: Dificuldade - copia do CHECKPOINT (bloco 0x667940): igual a 0x3F7604 em 9 savestates (Easy/Medium/ */
void task_remove(void *);
int FUN_0014fd40(void);
void task_Loading(void);
int card_command(int, int, int);
void debug_print(int, const char *, int);
s32 FUN_001622d8(void);                                   /* extern */
s32 FUN_0019b1f8(void);                                   /* extern */
s32 FUN_00330d90(void);                                   /* extern */
s32 lib_strcpy(s8 *, s8 *);                         /* extern */
extern char D_003D2600[];
extern s8 D_003FAFE2;
extern int D_003FB00C;
extern int D_003FB010;
typedef struct { s8 b[6]; } S6;
extern s32 D_003FAFE4;
extern s32 D_003FB008;

void task_Loading(void) {
    if (card_command(0x17, 0, 0) == 0) {
        if (card_command(0x14, 0, 0) == 0) {
            switch (D_003FAFE2) {
            case 0:
                card_command(0xB, D_003FB00C, 0);
                D_003FAFE2 = (u8) D_003FAFE2 + 1;
                break;
            case 1:
                card_command(0x13, D_003FB010, 0);
                D_003FAFE2 = (u8) D_003FAFE2 + 1;
                break;
            case 2:
                D_003FAFE8 = 1;
                D_003F7EE8 = 1;
                card_command(0xC, D_003FB00C, 0);
                if (FUN_0014fd40() != 0 || D_003FAC4C != 0) {
                    FUN_00330d90();
                    D_003F786C = 1;
                }
                D_003FAFE2 = (u8) D_003FAFE2 + 1;
                break;
            case 3: {
                s8 *pq = (s8 *) D_00667940;
                if (D_003FB008 != 0) {
                    FUN_001622d8();
                    FUN_0019b1f8();
                    D_003FAFE4 = 0;
                    *(S6 *) D_00575A18 = *(S6 *) D_003F7F10;
                } else {
                    lib_strcpy((s8 *) D_00575A18, pq);
                }
                D_003FAFE2 = (u8) D_003FAFE2 + 1;
                break;
            }
            case 4:
                if (D_003F6ECC == 0) {
                    if (D_003F6ED0 == 0) goto L;
                }
                break;
            }
        }
    } else {
        const char *pa = D_003D2600;
        s32 r = card_command(0x17, 0, 0);
        debug_print(0x8000, pa, r);
        card_command(0xC, D_003FB00C, 0);
    L:
        task_remove(task_Loading);
        D_003FAFE4 = 0;
        D_003FB008 = 0;
    }
}
