struct Node { char pad[0x28]; struct Node *prev; struct Node *next; };
struct List { char pad[0x68]; struct Node *head; };

void FUN_00331098(struct List *l, struct Node *n)
{
    struct Node *p;

    n->next = 0;
    if (l->head == 0) {
        l->head = n;
        n->prev = 0;
    } else {
        for (p = l->head; p->next != 0; p = p->next) {
        }
        n->prev = p;
        p->next = n;
    }
}
