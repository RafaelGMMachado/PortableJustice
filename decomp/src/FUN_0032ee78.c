/* Diz se existe na lista um nó com a chave dada. */
typedef int s32;

typedef struct Node {
    char pad0[0x44];
    s32 key;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
} List;

s32 FUN_0032ee78(List *list, s32 key)
{
    Node *n;

    for (n = list->head; n != 0; n = n->next) {
        if (n->key == key) {
            return 1;
        }
    }
    return 0;
}
