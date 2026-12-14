struct N { char pad[0x10]; int key; struct N *next; };
struct H {
    struct N **tbl;
    unsigned count;
    int used;
    char pad[0x1C];
    void *pool;
};
extern void FUN_0017cc70(void *, void *);

int FUN_0038ba88(struct H *h, int *key)
{
    int removed = 0;
    unsigned i;
    for (i = 0; i < h->count; i++) {
        struct N *n = h->tbl[i];
        struct N *prev = 0;
        while (n) {
            if (n->key == *key) {
                struct N *dead = n;
                removed++;
                if (prev == 0)
                    h->tbl[i] = n->next;
                else
                    prev->next = n->next;
                prev = n;
                n = n->next;
                FUN_0017cc70(h->pool, dead);
            } else {
                prev = n;
                n = n->next;
            }
        }
    }
    h->used -= removed;
    return removed;
}
