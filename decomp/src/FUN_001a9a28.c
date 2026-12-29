/* Remove o nome da tabela em +4, liberando o valor se pedido. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { s16 delta; s16 pad; u32 (*fn)(void *self); } Slot;
typedef struct { u8 pad00[8]; Slot hash; } KeyVtbl;
typedef struct { const KeyVtbl *vtbl; const char *name; } Key;
typedef struct Value Value;
typedef struct Node {
    s32 pad0;
    const char *name;
    Value *value;
    struct Node *next;
} Node;
typedef struct {
    Node **buckets;
    u32 count;
    u8 pad08[0x2C];
    s32 probing;
    u8 pad38[4];
} Map;

extern void IHashKey_construct(Key *key);
extern s32 lib_strcasecmp(const char *a, const char *b);
extern const KeyVtbl D_003B7518[];

static inline void key_init(Key *k, const char *name)
{
    IHashKey_construct(k);
    k->name = name;
    k->vtbl = D_003B7518;
}

static inline s32 map_find(Map *map, Key *key, Value **value)
{
    u32 index;
    Node *head;

    *value = 0;
    index = key->vtbl->hash.fn((u8 *)key + key->vtbl->hash.delta) % map->count;
    head = map->buckets[index];

    if (map->probing != 0) {
        u32 i = index;
        Node *n = head;

        for (;;) {
            if (n != 0 && lib_strcasecmp(n->name, key->name) == 0) {
                *value = n->value;
                return 1;
            }
            i = (i + 1) % map->count;
            n = map->buckets[i];
            if (n == 0 || i == index)
                break;
        }
    }
    if (head != 0) {
        do {
            if (lib_strcasecmp(head->name, key->name) == 0) {
                *value = head->value;
                return 1;
            }
            head = head->next;
        } while (head != 0);
    }
    return 0;
}

typedef struct { s16 delta; s16 pad; void (*fn)(void *self, Value *value); } ReleaseSlot;
typedef struct { u8 pad00[0x70]; ReleaseSlot release; } FactoryVtbl;
typedef struct { FactoryVtbl *vtbl; } Factory;
typedef struct { s16 delta; s16 pad; s32 (*fn)(void *self); } ModeSlot;
typedef struct { u8 pad00[0xB8]; ModeSlot mode; } SelfVtbl;
typedef struct { SelfVtbl *vtbl; Map map; u8 pad3C[0x3C]; u8 table2[4]; } Self;

extern Factory *FUN_0038c868(void);
extern s32 FUN_0038b7c8(Map *map, Key *key);
extern void FUN_0038ba88(void *table, Value **value);

static inline s32 mode(Self *self)
{
    return self->vtbl->mode.fn((u8 *)self + self->vtbl->mode.delta);
}

static inline void release(Value *value)
{
    Factory *f = FUN_0038c868();
    f->vtbl->release.fn((u8 *)f + f->vtbl->release.delta, value);
}

s32 StringManagerImpl_v11(Self *self, const char *name, s32 destroy)
{
    Key key;
    s32 r;

    if (name == 0) {
        return 0;
    }
    key_init(&key, name);
    if (mode(self) == 1 || destroy) {
        Value *value;

        if (map_find(&self->map, &key, &value) == 1) {
            if (mode(self) == 1) {
                FUN_0038ba88(self->table2, &value);
            }
            if (destroy) {
                do {
                    release(value);
                } while (0);
            }
        }
    }
    do {
        do {
        r = FUN_0038b7c8(&self->map, &key);
    } while (0);
    } while (0);
    do {
        key.vtbl = D_003B7518;
    } while (0);
    return r;
}
