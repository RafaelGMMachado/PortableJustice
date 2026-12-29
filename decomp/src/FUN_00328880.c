struct N {
    void *data;
    unsigned short id;
    char pad[0x1C - 6];
    struct N *prev;
    struct N *next;
};
struct Pool { char pad[4]; int *f4; char pad2[0x14]; int f1C; };
struct L { struct N *head; struct Pool pool; };
extern void FUN_0017cc70(struct Pool *p, struct N *n);

void *FUN_00328880(struct L *l, void *data, unsigned short id)
{
    struct N *n;
    struct N *prev;

    n = l->head;
    if (n) {
        prev = 0;
        do {
            if (n->id == id) {
                struct N *next = n->next;

                if (prev) {
                    prev->next = next;
                    if (next) {
                        next->prev = prev;
                    }
                } else {
                    l->head = next;
                    if (next) {
                        next->prev = 0;
                    }
                }
                if (!data) {
                    data = n->data;
                }
                FUN_0017cc70(&l->pool, n);
                return data;
            }
            prev = n;
            n = n->next;
        } while (n);
    }
    return 0;
}
