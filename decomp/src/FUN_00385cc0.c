/* Libera o bloco da HashTable e loga o uso (itens de 28 bytes). */
#include "../include/function_names.h"
typedef int s32;

typedef struct {
    char pad0[0x8];
    s32 items;
    char padC[0x1C];
    void *block;
    s32 capacity;
} HashTable;

extern void debug_print(s32 level, const char *fmt, ...);
extern void FUN_0017d000(void *block);
extern const char D_003CD948[];

void FUN_00385cc0(HashTable *self)
{
    if (self->block != 0) {
        FUN_0017d000(self->block);
    }
    debug_print(2, D_003CD948, self, self->items, self->capacity, 28, self->items * 28, self->capacity * 28);
}
