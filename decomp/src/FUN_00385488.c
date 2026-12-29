/* Remove uma chave de uma tabela de espalhamento e devolve o no ao pool. Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef unsigned char u8;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

typedef struct { s16 delta; s16 pad; u32 (*fn)(void *self); } Slot;
typedef struct { u8 pad00[8]; Slot hash; } KeyVtbl;
typedef struct { KeyVtbl *vtbl; } Key;

typedef struct Node {
    u8 key[0x18];
    struct Node *next;      /* 0x18 */
} Node;

typedef struct {
    Node **buckets;         /* 0x00 */
    u32 size;               /* 0x04 */
    s32 count;              /* 0x08 */
    u8 pad0C[0x1C];
    void *pool;             /* 0x28 */
} Table;

extern s32 CellHashKey_v2(Node *node, Key *key);
extern void FUN_0017cc70(void *pool, void *block);

s32 FUN_00385488(Table *table, Key *key)
{
    Node *prev = 0;
    u32 index = key->vtbl->hash.fn((u8 *)key + key->vtbl->hash.delta) % table->size;
    Node *node;

    for (node = table->buckets[index]; node != 0; prev = node, node = node->next) {
        if (CellHashKey_v2(node, key)) {
            if (prev != 0) {
                prev->next = node->next;
                FUN_0017cc70(table->pool, node);
            } else {
                table->buckets[index] = node->next;
                FUN_0017cc70(table->pool, node);
            }
            table->count--;
            return 1;
        }
    }
    return 0;
}
