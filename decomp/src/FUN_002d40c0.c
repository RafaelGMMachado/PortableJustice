#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { s32 id; } Handle;

extern s32 D_003F9ADC;
extern Handle D_006CBD60[4];
asm(".extern D_003F9ADC, 4");

extern void handle_set(Handle *, void *);

void FUN_002d40c0(void *obj)
{
    if (D_003F9ADC >= 4)
        D_003F9ADC = 0;
    handle_set(&D_006CBD60[D_003F9ADC], obj);
    D_003F9ADC++;
}
