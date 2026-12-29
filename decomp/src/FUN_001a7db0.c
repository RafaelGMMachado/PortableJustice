/* Devolve o item registrado com esse nome no mapa em +0x40, ou 0. Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

struct VEnt { s16 delta; s16 index; void (*fn)(void *, ...); };
typedef struct { struct VEnt *vt; const char *str; } __attribute__((aligned(16))) Key;
typedef struct Node { s32 pad0; const char *str; void *value; struct Node *next; } Node;
typedef struct { Node **buckets; u32 count; u8 pad08[0x2C]; s32 probing; } Map;
typedef struct { u8 pad00[0x40]; Map map; } Self;

extern struct VEnt D_003B74E8[];

extern void IHashKey_construct(Key *key);
extern s32 FUN_001487c0(const char *a, const char *b);

static inline u32 key_hash(Key *key)
{
    struct VEnt *e = &key->vt[1];

    return ((u32 (*)(void *))e->fn)((char *)key + e->delta);
}

static inline void map_find(Map *map, Key *key, void **value)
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
            if (n != 0 && FUN_001487c0(n->str, key->str) == 0) {
                *value = n->value;
                return;
            }
            i = (i + 1) % map->count;
            n = map->buckets[i];
            if (n == 0 || i == index)
                break;
        }
    }
    while (head != 0) {
        if (FUN_001487c0(head->str, key->str) == 0) {
            *value = head->value;
            return;
        }
        head = head->next;
    }
}

void *StringManagerImpl_v2(Self *self, const char *name)
{
    Key key;
    void *value;

    if (name == 0)
        return 0;
    IHashKey_construct(&key);
    key.str = name;
    key.vt = D_003B74E8;
    map_find(&self->map, &key, &value);
    key.vt = D_003B74E8;
    return value;
}
