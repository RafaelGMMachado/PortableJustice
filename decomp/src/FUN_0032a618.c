/* FUN_0032a618: inicia o estado global de leitura. Nomes sao hipoteses. */
#include "../include/common.h"

typedef struct State { void *owner; u8 a[0x18]; u8 b[0x24]; s32 flags; } State;

extern State D_006D18D0;
extern State *D_003FC014;
extern s32 D_003FC018, D_003FC01C;
extern void FUN_003297d0(void *, void *);
extern void FUN_00327dd0(void *, void *);

void FUN_0032a618(void *owner, void *a, void *b) {
    D_006D18D0.owner = owner;
    D_003FC014 = &D_006D18D0;
    D_006D18D0.flags = 0;
    if (a) FUN_003297d0(D_006D18D0.a, a);
    if (b) FUN_00327dd0(D_003FC014->b, b);
    D_003FC018 = 0;
    D_003FC01C = -1;
}
