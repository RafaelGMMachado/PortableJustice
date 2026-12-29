/* Construtor: vetor de ponteiros com `capacity` posições. Nomes são hipóteses. */
#include "../include/function_names.h"
typedef unsigned short u16;
typedef int s32;

typedef struct {
    void *items;          /* 0x00 */
    s32 count;            /* 0x04 */
    s32 capacity;         /* 0x08 */
    u16 unkC;             /* 0x0C */
    u16 padE;
    const void *vtbl;     /* 0x10 */
} FUN_00385df8_Self;

extern const char D_003B60D8[];
extern const char D_003CD8E8[];
extern void *FUN_0017b478(s32 size, const char *tag);

FUN_00385df8_Self *DArray_SharedString_construct(FUN_00385df8_Self *self, s32 capacity)
{
    self->count = 0;
    self->unkC = 0;
    self->capacity = capacity;
    self->vtbl = D_003B60D8;
    self->items = FUN_0017b478(capacity * 4, D_003CD8E8);
    return self;
}
