/* Repassa a chamada ao objeto de +4, com as flags 2 e, se +0x18 vale 1, 0x40 (hipótese). Irmã da FUN_002bce78. */
#include "../include/function_names.h"
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;

typedef struct VEnt { s16 delta; s16 index; void (*fn)(void *self, s32, s32, s32); } VEnt;
typedef struct Alvo { const VEnt *vtbl; } Alvo;
typedef struct Self { s32 x0; Alvo *alvo; char p8[0x10]; u8 x18; } Self;

void StandardAction_v14(Self *self, s32 a, u16 flags)
{
    if (self->x18 == 1)
        flags |= 0x40;
    self->alvo->vtbl[3].fn((char *)self->alvo + self->alvo->vtbl[3].delta, 0, a, flags | 2);
}
