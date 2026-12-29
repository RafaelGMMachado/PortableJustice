/* Destrutor: limpa a tabela em +4 e destroi os membros na ordem inversa. Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef unsigned char u8;

typedef struct { const char *vtbl; u8 m04[0x3C]; u8 m40[0x3C]; u8 m7C[0x3C]; u8 mB8[4]; } FUN_001a9ec0_Self;

extern const char D_003B73C8[];
extern void FUN_001a9f50(void);
extern void FUN_0038b218(void *table, void (*fn)(void));
extern void MemPool_destroy(void *m, int flags);
extern void HashTable_LongHashKey_SharedString_destroy(void *m, int flags);
extern void HashTable_UnicodeHashKey_SharedString_destroy(void *m, int flags);
extern void HashTable_AnsiHashKey_SharedString_destroy(void *m, int flags);
extern void StringManager_destroy(FUN_001a9ec0_Self *self, int flags);

void StringManagerImpl_destroy(FUN_001a9ec0_Self *self, int flags)
{
    self->vtbl = D_003B73C8;
    FUN_0038b218(self->m04, FUN_001a9f50);
    MemPool_destroy(self->mB8, 2);
    HashTable_LongHashKey_SharedString_destroy(self->m7C, 2);
    HashTable_UnicodeHashKey_SharedString_destroy(self->m40, 2);
    HashTable_AnsiHashKey_SharedString_destroy(self->m04, 2);
    StringManager_destroy(self, flags);
}
