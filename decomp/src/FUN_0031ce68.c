#include "../include/function_names.h"
typedef struct { int a, b, c; } HudEvent;     /* fila circular de 8 */
extern HudEvent D_006D1608[];
extern signed char D_003FBF8D;                /* escrita */
extern signed char D_003FBF8E;                /* leitura */

/* Põe um evento na fila e avança o índice de escrita (módulo 8). */
void card_event_push(int a, int b, int c)
{
    D_006D1608[D_003FBF8D].a = a;
    D_006D1608[D_003FBF8D].b = b;
    D_006D1608[D_003FBF8D].c = c;
    D_003FBF8D = (D_003FBF8D + 1) % 8;
}
