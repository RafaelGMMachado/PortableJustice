#include "../include/function_names.h"
extern char D_003F8534;
extern int D_003F7D90;
extern int movie_open(const char *name);

void menu_movie_play(const char *name)
{
    if (movie_open(name)) {
        D_003F8534 = 0;
        D_003F7D90 = 0;
    }
}
