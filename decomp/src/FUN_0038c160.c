/* Construtor de tabela com nome. Nomes são hipóteses. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct {
    s32 f0, f4, f8;      /* 0x00 */
    char name[0x1A];     /* 0x0C */
    u8 pad26[2];
    s32 f28, f2C, f30, f34;
    const void *vtbl;    /* 0x38 */
} Self;

extern const u8 D_003B74B8[];
extern char *lib_strncpy(char *dst, const char *src, s32 n); /* strncpy */
extern void FUN_0038bf40(Self *self, u32 n, s32 keep);

Self *HashTable_UnicodeHashKey_SharedString_construct(Self *self, u32 n, const char *name)
{
    self->f0 = 0;
    self->f4 = 0;
    self->f8 = 0;
    self->f28 = 0;
    self->f2C = 0;
    self->f30 = 0;
    self->f34 = 0;
    self->vtbl = D_003B74B8;
    lib_strncpy(self->name, name, 0x19);
    self->name[0x19] = 0;
    FUN_0038bf40(self, n, 1);
    return self;
}
