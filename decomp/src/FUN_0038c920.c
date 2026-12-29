/* Hash de Thomas Wang da chave de 64 bits em +8, truncado para 32 bits. */
#include "../include/function_names.h"
typedef int s32;
typedef unsigned int u64 __attribute__((mode(DI)));

typedef struct {
    char pad0[0x8];
    u64 key;
} Item;

s32 LongHashKey_v1(Item *self)
{
    u64 key = self->key;

    key += ~(key << 15);
    key ^= key >> 10;
    key += key << 3;
    key ^= key >> 6;
    key += ~(key << 11);
    key ^= key >> 16;
    return (s32)key;
}
