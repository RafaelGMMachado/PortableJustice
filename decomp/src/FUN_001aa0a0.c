/* Cria um no para `id`, insere na tabela em +4 e, se o filtro aceitar, tambem na de +0x7C.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef int s64 __attribute__((mode(DI)));

typedef struct { s16 delta; s16 pad; void *(*fn)(void *self); } Slot;
typedef struct { u8 pad00[0x68]; Slot slot68; } FactoryVtbl;
typedef struct { FactoryVtbl *vtbl; } Factory;
typedef struct { s32 id; s32 refs; } Node;
typedef struct { const char *vtbl; s32 id; } Key;
typedef struct { const char *vtbl; s64 id; } Key2;
typedef struct { s16 delta; s16 pad; s32 (*fn)(void *self); } SelfSlot;
typedef struct { u8 pad00[0xB8]; SelfSlot slotB8; } SelfVtbl;
typedef struct { SelfVtbl *vtbl; u8 table[0x78]; u8 table2[4]; } Self;

extern Factory *FUN_0038c868(void);
extern Node *FUN_001a74c8(void *pool);
extern void IHashKey_construct(void *key);
extern void FUN_0038b900(void *table, Key *key, Node **node);
extern void FUN_0038b380(void *table, Key2 *key, Node **node);
extern const char D_003B7518[];
extern const char D_003B7548[];

static inline void key_init(Key *k, s32 id)
{
    IHashKey_construct(k);
    k->vtbl = D_003B7518;
    k->id = id;
}

static inline void key2_init(Key2 *k, s64 id)
{
    IHashKey_construct(k);
    k->id = id;
    k->vtbl = D_003B7548;
}

Node *FUN_001aa0a0(Self *self, s32 id)
{
    Factory *f;
    struct { Node *p; } node;
    Key key;

    f = FUN_0038c868();
    node.p = FUN_001a74c8(f->vtbl->slot68.fn((u8 *)f + f->vtbl->slot68.delta));
    node.p->id = id;
    key_init(&key, id);
    FUN_0038b900(self->table, &key, &node.p);
    if (self->vtbl->slotB8.fn((u8 *)self + self->vtbl->slotB8.delta)) {
        Key2 key2;

        key2_init(&key2, id);
        FUN_0038b380(self->table2, &key2, &node.p);
        key2.vtbl = D_003B7548;
    }
    key.vtbl = D_003B7518;
    return node.p;
}
