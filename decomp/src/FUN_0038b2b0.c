/* Percorre a tabela de espalhamento chamando fn(no, &no->dado) ate ela devolver 0. Nomes sao hipoteses. */
typedef int s32;
typedef unsigned int u32;

typedef struct FUN_0038b2b0_Node { s32 pad00[2]; s32 data; struct FUN_0038b2b0_Node *next; } FUN_0038b2b0_Node;
typedef struct { FUN_0038b2b0_Node **buckets; u32 count; } FUN_0038b2b0_Table;
typedef s32 (*FUN_0038b2b0_Fn)(FUN_0038b2b0_Node *node, s32 *data);

void FUN_0038b2b0(FUN_0038b2b0_Table *table, FUN_0038b2b0_Fn fn)
{
    u32 i;
    FUN_0038b2b0_Node *n;

    for (i = 0; i < table->count; i++) {
        for (n = table->buckets[i]; n != 0; n = n->next) {
            if (!fn(n, &n->data))
                return;
        }
    }
}
