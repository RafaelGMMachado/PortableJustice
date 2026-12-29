#include "../include/function_names.h"
asm(".extern D_003F71DC, 4");
struct E { int a, b, c, d; };
extern int D_003F71DC;
extern int D_003FAA04;
extern struct E D_004C2280[][2048];
extern struct E *D_004D2280[][8];

/* Troca o quadro (0/1) e reserva os 8 primeiros elementos da lista dele. */
void dma_list_begin_frame(void)
{
    int i;

    D_003F71DC ^= 1;
    D_003FAA04 = 0;
    i = 0;
    do {
        int c = D_003FAA04;
        struct E *e;

        e = &D_004C2280[D_003F71DC][c];
        D_004D2280[D_003F71DC][i] = e;
        c++;
        D_003FAA04 = c;
        e->d = 0;
        i++;
    } while (i < 8);
}
