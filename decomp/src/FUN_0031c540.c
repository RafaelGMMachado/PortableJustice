#include "../include/function_names.h"
extern char D_003F8534;
extern int D_003F7D90;
extern void FUN_00319a40(int);

void menu_movie_stop(int a)
{
    if (!a) {
        D_003F8534 = 1;
        D_003F7D90 = 1;
    }
    FUN_00319a40(0);
}
