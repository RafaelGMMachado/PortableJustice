/* Grava (cria ou copia) a entrada da chave de tres nomes no mapa em +0x18. Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct { s32 type; s32 a; s32 b; } Entry;
struct VEnt { s16 delta; s16 index; void (*fn)(void *, ...); };
typedef struct { struct VEnt *vt; u32 data[7]; } Key;
typedef struct Node { u8 pad00[0x14]; Entry *value; struct Node *next; } Node;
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

static inline s32 map_find(Map *map, Key *key, Entry **value)
{
    u32 index;
    Node *head;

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


typedef struct { u32 pad; Name *name; } Owner;
extern void FUN_00385618(Map *map, Key *key, Entry **value);

static inline void set(Self *self, Owner *a, Name *b, Name *c, Entry *entry)
{
    Key key;
    char pad1[sizeof(Key)];
    Entry *found;
    u32 cid;

    CellHashKey_construct(&key);
    /* asm vazios (sem código): só prendem a ordem das cargas antes da chamada como no original:
       c->id, depois o zero de found, depois b->id */
    asm("" : "=r"(c) : "0"(c));
    cid = c->id;
    asm("" : "=r"(c) : "0"(c), "m"(found));
    found = 0;
    FUN_0015e6a0(&key, a->name->id, b->id, cid);
    map_find(&self->map, &key, &found);
    if (found == 0) {
        FUN_00385618(&self->map, &key, &entry);
        found = entry;
    } else {
        *found = *entry;
    }
}

void FUN_0015cad0(Self *self, Owner *a, Entry *entry, Name *b, Name *c)
{
    char pad0[sizeof(Key)];
    set(self, a, b, c, entry);
}
