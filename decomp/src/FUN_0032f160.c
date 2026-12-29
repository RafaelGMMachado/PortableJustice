/* Remove da lista o no com a chave dada e libera o objeto dele. Nomes sao hipoteses. */
typedef int s32;

typedef struct Node {
    void *obj;              /* 0x00 */
    char pad4[0x40];
    s32 key;                /* 0x44 */
    struct Node *next;      /* 0x48 */
    struct Node *prev;      /* 0x4C */
} Node;

typedef struct {
    Node *head;
} List;

extern s32 FUN_0032ee78(List *list, s32 key);
extern void FUN_0032a900(void *obj, s32 flags);
extern void FUN_0017c7e8(void *p);

void FUN_0032f160(List *list, s32 key)
{
    Node *prev;
    Node *node;
    Node *found;

    if (key == 0 || !FUN_0032ee78(list, key))
        return;
    found = 0;
    for (node = prev = list->head; node != 0; prev = node, node = node->next) {
        if (node->key == key) {
            found = node;
            break;
        }
    }
    if (found == 0)
        return;
    prev->next = found->next;
    if (found->next != 0)
        found->next->prev = prev;
    if (found->obj != 0)
        FUN_0032a900(found->obj, 3);
    found->obj = 0;
    found->prev = 0;
    found->next = 0;
    FUN_0017c7e8(found);
}
