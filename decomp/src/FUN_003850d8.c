/* push_back de um vetor de palavras. Nomes são hipóteses. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct { s32 *data; s32 size; s32 capacity; } Vec;

extern void FUN_00385088(Vec *v);

void FUN_003850d8(Vec *v, s32 *value)
{
    if (v->size == v->capacity)
        FUN_00385088(v);
    v->data[v->size] = *value;
    v->size++;
}
