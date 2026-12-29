/* Procura o nome na tabela em +4; se nao achar (ou se pedido), cria. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

/* O original alinha em 8 bytes o ponto de juncao depois da busca; sem efeito no port. */
#ifdef __mips__
#define ALIGN8() asm(".p2align 3")
#else
#define ALIGN8()
#endif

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
        ALIGN8();
    }
    return 0;
}

typedef struct { s32 pad0; Map map; } Self;
extern Value *FUN_001aa0a0(Self *self, const char *name);

Value *StringManagerImpl_v8(Self *self, const char *name, s32 create)
{
    Key key;
    struct { Value *p; } r;

    if (name == 0) {
        return 0;
    }
    key_init(&key, name);
    r.p = 0;
    if (!create) {
        map_find(&self->map, &key, &r.p);
        if (r.p != 0) {
            key.vtbl = D_003B7518;
            return r.p;
        }
    }
    do {
        r.p = FUN_001aa0a0(self, name);
    } while (0);
    key.vtbl = D_003B7518;
    return r.p;
}
