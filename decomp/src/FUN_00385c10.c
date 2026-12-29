/* Construtor de vetor com capacidade 30. Nomes são hipóteses. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct {
    void *data;        /* 0x00 */
    s32 count;         /* 0x04 */
    s32 capacity;      /* 0x08 */
    u16 flags;         /* 0x0C */
    const void *vtbl;  /* 0x10 */
} Self;

extern const u8 D_003B6078[];
extern const char D_003CD8E8[];
extern void *FUN_0017b478(s32 size, const char *tag);

Self *DArray_GadsManagerImpl_LoadData_construct(Self *self)
{
    self->count = 0;
    self->flags = 0;
    self->capacity = 30;
    self->vtbl = D_003B6078;
    self->data = FUN_0017b478(0x5A0, D_003CD8E8);
    return self;
}
