/* push_back de um vetor de itens de 12 bytes. Nomes são hipóteses. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct { s32 a, b, c; } Item;
typedef struct { Item *data; s32 size; s32 capacity; } Vec;

extern void FUN_003866a0(Vec *v);

void FUN_003866f0(Vec *v, Item *value)
{
    if (v->size == v->capacity)
        FUN_003866a0(v);
    v->data[v->size] = *value;
    v->size++;
}
