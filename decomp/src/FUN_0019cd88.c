/* Devolve ao heap AMX os blocos usados e zera a contagem. Nomes são hipóteses. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct {
    u8 pad00[8];
    u8 heap[0xDC - 8];   /* 0x08 */
    u8 count;            /* 0xDC */
    u8 pad[3];
    s32 value[4];        /* 0xE0 */
    s32 used[4];         /* 0xF0 */
} Self;

extern void FUN_00325e20(void *heap, s32 addr);

void FUN_0019cd88(Self *self)
{
    s32 i;

    for (i = 0; i < self->count; i++) {
        if (self->used[i] != 0)
            FUN_00325e20(self->heap, self->value[i]);
    }
    self->count = 0;
}
