#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { u8 pad[0x10]; s8 f10; u8 rest[0x34 - 0x11]; } Ent;

extern s32 card_command(s32 a0, void *a1, s32 a2);
extern void debug_print(s32 a0, void *a1, ...);
extern void FUN_0019b7f0(s32 a0);
extern void FUN_0019b7d0(void);
extern s32 FUN_0019a030(void);
extern void FUN_0015f510(s32 a0);
extern void task_remove(void *p);

extern char D_003D24D0[], D_003D24F0[], D_003D2508[], D_003D2520[], D_003D2540[];
extern char D_003D2568[], D_003D2588[], D_003D25A0[], D_003D25C0[];
extern s32 D_003FA244;
extern s8 D_003FAFE2;
extern s8 D_006D0553[];
extern s32 D_003FAFF8;
extern s32 D_003FB018;
extern void *D_003FB00C;
extern void *D_003FB010;
extern Ent D_006D05A0[];

void task_SilentSave(void)
{
    s8 temp_v0;
    s32 v;
    Ent *base;

    if (card_command(0x14, 0, 0)) return;
    if (card_command(0x17, 0, 0)) FUN_0019b7f0(-1);
    debug_print(0x8000, D_003D24D0, (s32) D_003FAFE2);
    temp_v0 = (u8) D_003FAFE2 + 1;
    switch (temp_v0) {
    case 1:
        debug_print(0x8000, D_003D24F0);
        card_command(1, 0, 0);
        FUN_0019b7d0();
        break;
    case 2:
        debug_print(0x8000, D_003D2508);
        if (D_006D0553[0] && !D_003FAFF8) {
            debug_print(0x8000, D_003D2520);
            FUN_0019b7f0(-1);
            break;
        }
        v = FUN_0019a030();
        if (v == -1) {
            task_remove((void *) task_SilentSave);
        } else {
            debug_print(0x8000, D_003D2540);
            card_command(0xB, D_003FB00C, 0);
            FUN_0019b7d0();
        }
        break;
    case 3:
        debug_print(0x8000, D_003D2568);
        card_command(2, 0, 0);
        FUN_0019b7d0();
        break;
    case 4:
        debug_print(0x8000, D_003D2588);
        base = D_006D05A0;
        v = FUN_0019a030();
        if (base[v].f10) {
            card_command(8, &D_003FB018, 0);
        }
        FUN_0019b7d0();
        break;
    case 5:
        debug_print(0x8000, D_003D25A0);
        card_command(0xD, D_003FB010, 0);
        FUN_0019b7d0();
        break;
    case 6:
        debug_print(0x8000, D_003D25C0);
        card_command(0xC, D_003FB00C, 0);
        D_003FAFF8 = 0;
        task_remove((void *) task_SilentSave);
        break;
    case 0:
        if (card_command(0x17, 0, 0)) {
            v = FUN_0019a030();
            if (v != -1) {
                if (D_003FB018 > 0) {
                    D_003FA244 = D_003FB018;
                    FUN_0015f510(3);
                } else {
                    FUN_0015f510(1);
                }
            }
            task_remove((void *) task_SilentSave);
        } else if (D_006D0553[0] && !D_003FAFF8) {
            task_remove((void *) task_SilentSave);
            FUN_0015f510(2);
        }
        break;
    }
}
