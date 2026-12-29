/* Destrutor. Nomes são hipóteses. */
#include "../include/function_names.h"
typedef unsigned char u8;
typedef int s32;

typedef struct {
    s32 unk0;
    u8 list[4]; /* 0x04 */
} FUN_00328548_Self;

extern void FUN_003285b0(FUN_00328548_Self *self);
extern void FUN_0017cc90(void *list);
extern void MemPool_destroy(void *list, s32 flags);
extern void FUN_0017c7e8(void *ptr);

void FUN_00328548(FUN_00328548_Self *self, s32 flags)
{
    FUN_003285b0(self);
    FUN_0017cc90(self->list);
    MemPool_destroy(self->list, 2);
    if (flags & 1)
        FUN_0017c7e8(self);
}
