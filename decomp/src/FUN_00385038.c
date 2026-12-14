/* Realoca o vetor para nova capacidade. Nomes são hipóteses. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

struct Vec { void *data; u32 count; u32 cap; };

extern void *FUN_0017b4b8(void *, s32);

void FUN_00385038(struct Vec *self, u32 cap)
{
    self->cap = cap;
    self->data = FUN_0017b4b8(self->data, cap * 4);
    if (self->cap < self->count)
        self->count = self->cap;
}
