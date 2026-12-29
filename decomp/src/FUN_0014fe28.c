/* Three calls, then sets a flag. */
#include "../include/function_names.h"
extern void menu_audio_stop();
extern void menu_movie_stop(int);
extern void menu_movie_play(int);
extern int D_003FAB40;

void FUN_0014fe28(int a)
{
    menu_audio_stop();
    menu_movie_stop(1);
    menu_movie_play(a);
    D_003FAB40 = 1;
}
