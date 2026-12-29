/* push_back de um vetor de itens de 52 bytes. Nomes sao hipoteses. */
typedef int s32;

typedef struct { s32 w[13]; } Item;
typedef struct { Item *data; s32 size; s32 capacity; } Vec;

extern void FUN_00381a80(Vec *v);

void FUN_00381ad0(Vec *v, Item *value)
{
    if (v->size == v->capacity)
        FUN_00381a80(v);
    v->data[v->size] = *value;
    v->size++;
}
