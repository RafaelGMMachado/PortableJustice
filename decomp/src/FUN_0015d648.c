/* Procura no mapa em +0x18 a chave montada com os tres nomes; diz se achou. Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

struct VEnt { s16 delta; s16 index; void (*fn)(void *, ...); };
typedef struct { struct VEnt *vt; u32 data[7]; } Key;
typedef struct Node { u8 pad00[0x14]; s32 value; struct Node *next; } Node;
typedef struct { Node **buckets; u32 count; u8 pad08[0x2C]; s32 probing; } Map;
typedef struct { u8 pad00[0x18]; Map map; } Self;
typedef struct { u32 id; } Name;

extern void CellHashKey_construct(Key *key);
extern void FUN_0015e6a0(Key *key, u32 a, u32 b, u32 c);
extern s32 CellHashKey_v2(Node *node, Key *key);

static inline u32 key_hash(Key *key)
{
    struct VEnt *e = &key->vt[1];

    return ((u32 (*)(void *))e->fn)((char *)key + e->delta);
}

static inline s32 map_find(Map *map, Key *key, s32 *value)
{
    u32 index;
    Node *head;

    *value = 0;
    index = key_hash(key) % map->count;
    head = map->buckets[index];

    if (map->probing != 0) {
        u32 i = index;
        Node *n = head;

        for (;;) {
            if (n != 0 && CellHashKey_v2(n, key) != 0) {
                *value = n->value;
                return 1;
            }
            i = (i + 1) % map->count;
            n = map->buckets[i];
            if (n == 0 || i == index)
                break;
        }
    }
    while (head != 0) {
        if (CellHashKey_v2(head, key) != 0) {
            *value = head->value;
            return 1;
        }
        head = head->next;
    }
    return 0;
}

s32 GadsManagerImpl_v16(Self *self, Name *a, Name *b, Name *c)
{
    Key key;
    s32 value;

    CellHashKey_construct(&key);
    FUN_0015e6a0(&key, a->id, b->id, c->id);
    return map_find(&self->map, &key, &value);
}
