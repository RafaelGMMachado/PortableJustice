/* Percorre uma tabela hash chamando `fn` em cada nó, até ela devolver 0. Nomes são hipóteses. */
typedef unsigned char u8;
typedef int s32;
typedef unsigned int u32;

typedef struct FUN_0038b218_Node {
    u8 pad00[8];
    u8 value[4];                    /* 0x08 */
    struct FUN_0038b218_Node *next; /* 0x0C */
} FUN_0038b218_Node;

typedef struct {
    FUN_0038b218_Node **buckets; /* 0x00 */
    u32 count;                   /* 0x04 */
} FUN_0038b218_Table;

void FUN_0038b218(FUN_0038b218_Table *self, s32 (*fn)(FUN_0038b218_Node *, void *))
{
    u32 i;
    FUN_0038b218_Node *node;

    for (i = 0; i < self->count; i++) {
        for (node = self->buckets[i]; node != 0; node = node->next) {
            if (fn(node, node->value) == 0)
                return;
        }
    }
}
