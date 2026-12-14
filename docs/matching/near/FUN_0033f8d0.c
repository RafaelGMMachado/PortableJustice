extern void FUN_0017c808(int);
extern void FUN_0017c7e8(void *);
struct N { int data; struct N *next; };
void FUN_0033f8d0(struct N **list) {
    struct N *t = *list;
    struct N *n = t;
    if (t) {
        struct N *cur = n;
        do {
            n = n->next;
            if (cur->data)
                FUN_0017c808(cur->data);
            FUN_0017c7e8(cur);
            cur = n;
        } while (n);
    }
    *list = 0;
}
