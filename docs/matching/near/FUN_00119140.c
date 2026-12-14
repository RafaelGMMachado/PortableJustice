struct N { void *a; void *b; int c; struct N *next; };
struct L { struct N *head; };
extern void FUN_0017c808(void *p);
extern void FUN_0017c7e8(struct N *n);

void FUN_00119140(struct L *l)
{
    struct N *n = l->head;
    struct N *cur;
    if (n) {
        cur = n;
        do {
            n = n->next;
            if (cur->a) {
                FUN_0017c808(cur->a);
                cur->a = 0;
            } else if (cur->b) {
                FUN_0017c808(cur->b);
                cur->b = 0;
            }
            FUN_0017c7e8(cur);
            cur = n;
        } while (n);
        l->head = 0;
    } else
        l->head = 0;
}
