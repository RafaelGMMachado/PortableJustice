#include "../include/function_names.h"
extern void *D_006C2DCC[];
extern int D_003F85F8;
extern int D_003F85FC;
extern int actor_get_flags(void *);
int script_setBestActivePlayer(void)
{
    if ((!D_006C2DCC[0] || (actor_get_flags(D_006C2DCC[0]) & 0x800000)) && D_003F85F8 == 2) {
        D_003F85FC = 1;
    } else {
        D_003F85FC = 0;
    }
    return D_003F85FC;
}
