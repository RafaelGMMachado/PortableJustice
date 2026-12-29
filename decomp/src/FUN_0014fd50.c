/* FUN_0014fd50: reinicia o estado e copia o nome inicial para D_00575A18. Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef signed char s8; typedef int s32;

typedef struct { char s[8]; } Name8;
typedef struct { char s[6]; } Name6;

__asm__(".extern D_003FAB40, 4");
__asm__(".extern D_003F7D90, 1");

extern s32 D_003FAB24;
extern s32 D_003FAB40;
extern s8 D_003F7D90;
extern s32 D_003FAB38;
extern s32 D_003FAB34;
extern s32 D_003F6ED4;
extern char D_00575A18[];
extern Name8 D_003F7440[];
extern Name6 D_003F7448[];

extern void FUN_00147c78(s32);
extern void menu_audio_stop(void);
extern void menu_movie_stop(s32);
extern void task_remove(void (*)(void));
extern void task_frontendRunTask(void);

void FUN_0014fd50(void)
{
    D_003FAB24 = 0;
    D_003FAB40 = 0;
    FUN_00147c78(4);
    D_003F7D90 = 1;
    menu_audio_stop();
    menu_movie_stop(1);
    task_remove(task_frontendRunTask);
    if (D_003FAB38 != 0) {
        D_003F6ED4 = 1;
        *(Name8 *)D_00575A18 = D_003F7440[0];
    } else if (D_003FAB34 == 0) {
        *(Name6 *)D_00575A18 = D_003F7448[0];
    }
}
