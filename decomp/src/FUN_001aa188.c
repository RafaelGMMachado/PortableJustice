/* Cria um no para `id`, insere na tabela em +0x40 e o devolve. Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef int s32;
typedef short s16;
typedef unsigned char u8;

typedef struct { s16 delta; s16 pad; void *(*fn)(void *self); } FUN_001aa188_Slot;
typedef struct { u8 pad00[0x68]; FUN_001aa188_Slot slot68; } FUN_001aa188_Vtbl;
typedef struct { FUN_001aa188_Vtbl *vtbl; } FUN_001aa188_Factory;
typedef struct { s32 id; s32 refs; } FUN_001aa188_Node;
typedef struct { const char *vtbl; s32 id; } FUN_001aa188_Key;
typedef struct { u8 pad00[0x40]; u8 table[4]; } FUN_001aa188_Self;

extern FUN_001aa188_Factory *FUN_0038c868(void);
extern FUN_001aa188_Node *FUN_001a74c8(void *pool);
extern void IHashKey_construct(FUN_001aa188_Key *key);
extern void FUN_0038b640(void *table, FUN_001aa188_Key *key, FUN_001aa188_Node **node);
extern const char D_003B74E8[];

FUN_001aa188_Node *FUN_001aa188(FUN_001aa188_Self *self, s32 id)
{
    FUN_001aa188_Factory *f;
    struct { FUN_001aa188_Node *p; } node;
    FUN_001aa188_Key key;

    f = FUN_0038c868();
    node.p = FUN_001a74c8(f->vtbl->slot68.fn((u8 *)f + f->vtbl->slot68.delta));
    node.p->id = id;
    node.p->refs = 1;
    IHashKey_construct(&key);
    key.id = id;
    key.vtbl = D_003B74E8;
    FUN_0038b640(self->table, &key, &node.p);
    key.vtbl = D_003B74E8;
    return node.p;
}
