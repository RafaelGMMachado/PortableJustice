#include "../include/function_names.h"
asm(".extern D_003FB00C, 4");

typedef signed char s8;
typedef int s32;

extern s8 D_003FAFE2;
extern s32 D_003FB00C;
extern s32 D_003FB010;

extern s32 card_command(s32, s32, s32);
extern void task_remove(void (*)(void));

/* Sequencia de avisos em 3 passos; no ultimo passo agenda a si mesma. */
void task_Delete_Save_Game(void)
{
    s32 msg;

    if (card_command(0x17, 0, 0) != 0) {
        return;
    }
    if (card_command(0x14, 0, 0) != 0) {
        return;
    }
    msg = D_003FB00C;
    if (D_003FAFE2 == 0) {
        goto step0;
    }
    if (D_003FAFE2 > 0) {
        switch (D_003FAFE2) {
        case 1:
            goto step1;
        case 2:
            goto step2;
        }
    }
    return;
step0:
    card_command(0xB, msg, 0);
    D_003FAFE2++;
    return;
step1:
    card_command(0xF, D_003FB010, 0);
    D_003FAFE2++;
    return;
step2:
    card_command(0xC, msg, 0);
    task_remove(task_Delete_Save_Game);
}
