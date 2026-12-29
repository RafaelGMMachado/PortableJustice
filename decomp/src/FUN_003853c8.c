/* push_back de um vetor de itens de 48 bytes. Nomes sao hipoteses. */
typedef int s32;

typedef struct { s32 w[12]; } Item;
typedef struct { Item *data; s32 size; s32 capacity; } Vec;

extern void FUN_00385378(Vec *v);

void FUN_003853c8(Vec *v, Item *value)
{
    if (v->size == v->capacity)
        FUN_00385378(v);
    v->data[v->size] = *value;
    v->size++;
}
