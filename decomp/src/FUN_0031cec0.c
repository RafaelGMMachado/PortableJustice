#include "../include/function_names.h"
typedef struct { int a, b, c; } HudEvent;     /* fila circular de 8 */
extern HudEvent D_006D1608[];
extern signed char D_003FBF8D;                /* escrita */
extern signed char D_003FBF8E;                /* leitura */

/* Próximo evento da fila, ou nulo se vazia; sem `peek`, avança o índice de leitura (módulo 8). */
HudEvent *card_event_pop(int peek)
{
    HudEvent *e;

    if (D_003FBF8E == D_003FBF8D)
        return 0;
    e = &D_006D1608[D_003FBF8E];
    if (!peek)
        D_003FBF8E = (D_003FBF8E + 1) % 8;
    return e;
}
