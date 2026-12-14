struct N { int a; int b; struct N *next; };
extern int FUN_0017c808(int);
extern int FUN_0017c7e8(void *);

void FUN_00340080(struct N **head)
{
    struct N *next = *head;
    struct N *cur;
    if (next) {
        do {
            int p;
            cur = next;
            next = cur->next;
            p = cur->a;
            if (p) {
                FUN_0017c808(p);
                cur->a = 0;
            }
            p = cur->b;
            if (p) {
                FUN_0017c808(p);
                cur->b = 0;
            }
            FUN_0017c7e8(cur);
        } while (next);
    }
    *head = 0;
}
