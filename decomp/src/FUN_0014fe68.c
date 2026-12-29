#include "../include/function_names.h"
extern int D_003FAB5C;
extern int D_003FAB40;
extern float D_003F7F80;
extern char D_00572870[];
asm(".extern D_003FAB40, 4");
asm(".extern D_003F7F80, 4");
extern int menu_movie_is_playing(void);
extern void menu_movie_stop(int);
extern void menu_movie_play(char *);
extern void menu_movie_set_volume(float);

void FUN_0014fe68(void)
{
    if (menu_movie_is_playing())
        menu_movie_stop(1);
    D_003FAB5C = 0;
    D_003FAB40 = 0;
    menu_movie_play(D_00572870);
    menu_movie_set_volume(D_003F7F80);
}
