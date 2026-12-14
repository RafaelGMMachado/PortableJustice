struct N { char pad[0xC]; struct N *next; };
struct H {
    struct N **tbl;
    unsigned count;
    int used;
    char pad[0x1C];
    void *pool;
};
extern void FUN_0017cc70(void *, void *);

void FUN_0038c1e0(struct H *h)
{
    unsigned i;
    for (i = 0; i < h->count; i++) {
        struct N *n = h->tbl[i];
        if (n) {
            struct N *cur;
            do {
                cur = n;
                n = n->next;
                FUN_0017cc70(h->pool, cur);
            } while (n);
        }
        h->tbl[i] = 0;
    }
    h->used = 0;
}
