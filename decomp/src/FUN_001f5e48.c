#include "../include/function_names.h"
#include "../include/common.h"

typedef struct S {
    s8 b0;
    u8 pad1[3];
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    char *f14;
} S;

typedef struct {
    s32 n;
} Relogio;

extern char D_003B8EE8[];
extern Relogio D_003F736C;

S *Power_StateManager_construct(S *s)
{
    s->f14 = D_003B8EE8;
    s->b0 = 0x7F;
    s->f4 = D_003F736C.n;
    s->f8 = 0;
    s->fC = 0;
    return s;
}
