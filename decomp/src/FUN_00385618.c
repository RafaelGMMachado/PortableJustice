#include "../include/function_names.h"
#include "../include/common.h"

struct VEnt { s16 delta; s16 index; u32 (*fn)(void *); };
typedef struct { struct VEnt *vt; u32 data[7]; } Key;
typedef struct { s32 type; s32 a; s32 b; } Entry;
typedef struct Node { u8 pad00[0x14]; Entry *value; struct Node *next; } Node;
typedef struct {
    Node **buckets;
    u32 count;
    s32 used;
    u8 pad0C[0x1C];
    void *pool;
    u8 pad2C[4];
    s32 reuse;
    s32 probing;
} Map;

void CellHashKey_v3(Node *node, Key *key);
Node *FUN_0017cbf8(void *pool);
Node *FUN_003855f0(Node *node);

static inline u32 key_hash(Key *key)
{
    struct VEnt *e = &key->vt[1];

    return e->fn((char *)key + e->delta);
}

void FUN_00385618(Map *map, Key *key, Entry **value)
{
    u32 h = key_hash(key) % map->count;
    u32 index = h;
    Node *node;

    map->used++;
    if (map->buckets[index] != 0) {
        if (map->probing != 0) {
            u32 i;
            for (i = (index + 1) % map->count; i != h; i = (i + 1) % map->count) {
                if (map->buckets[i] == 0) {
                    break;
                }
            }
            index = i;
        }
        node = map->buckets[index];
        if (node != 0 && map->reuse != 0) {
            CellHashKey_v3(node, key);
            node->value = *value;
            node->next = 0;
            return;
        }
    }
    node = FUN_0017cbf8(map->pool);
    if (node != 0) {
        node = FUN_003855f0(node);
    }
    CellHashKey_v3(node, key);
    node->value = *value;
    node->next = map->buckets[index];
    map->buckets[index] = node;
}
