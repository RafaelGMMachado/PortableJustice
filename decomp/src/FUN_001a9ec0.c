/* Destrutor: limpa a tabela em +4 e destroi os membros na ordem inversa. Nomes sao hipoteses. */
typedef unsigned char u8;

typedef struct { const char *vtbl; u8 m04[0x3C]; u8 m40[0x3C]; u8 m7C[0x3C]; u8 mB8[4]; } FUN_001a9ec0_Self;

extern const char D_003B73C8[];
extern void FUN_001a9f50(void);
extern void FUN_0038b218(void *table, void (*fn)(void));
extern void FUN_0017cb00(void *m, int flags);
extern void FUN_0038c598(void *m, int flags);
extern void FUN_0038c280(void *m, int flags);
extern void FUN_0038bec8(void *m, int flags);
extern void FUN_001aa2f8(FUN_001a9ec0_Self *self, int flags);

void FUN_001a9ec0(FUN_001a9ec0_Self *self, int flags)
{
    self->vtbl = D_003B73C8;
    FUN_0038b218(self->m04, FUN_001a9f50);
    FUN_0017cb00(self->mB8, 2);
    FUN_0038c598(self->m7C, 2);
    FUN_0038c280(self->m40, 2);
    FUN_0038bec8(self->m04, 2);
    FUN_001aa2f8(self, flags);
}
