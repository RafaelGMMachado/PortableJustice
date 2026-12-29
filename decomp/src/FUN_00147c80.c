#include "../include/function_names.h"
struct VEnt { short delta; short index; int (*fn)(void *); };
struct G { struct VEnt *vt; };
extern struct G *D_003F81D0;
extern struct { char p[8]; volatile int c; } D_004D5B78;
extern void FUN_0031c410(int);
extern void string_manager_create(void);
extern void FUN_00172dc8(void);
extern void display_begin_draw(int, int, int);
extern void FlushCache(int);
extern void display_begin_frame(void);
extern int menu_movie_is_playing(void);
extern void FUN_0011afd0(void);

void FUN_00147c80(int a, int b)
{
    int t;
    FUN_0031c410(5);
    if (D_003F81D0 == 0)
        string_manager_create();
    D_003F81D0->vt[19].fn((char *)D_003F81D0 + D_003F81D0->vt[19].delta);
    FUN_00172dc8();
    t = D_004D5B78.c;
    display_begin_draw(a, b, t);
    FlushCache(0);
    display_begin_frame();
    if (menu_movie_is_playing() == 0)
        FUN_0011afd0();
}
