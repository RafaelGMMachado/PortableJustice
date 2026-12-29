#include "../include/function_names.h"
struct VEnt { short delta; short index; unsigned (*fn)(void *); };
struct K { struct VEnt *vt; int key; };
struct N { char pad[4]; int key; int pad8; struct N *next; };
struct H {
    struct N **tbl;
    unsigned count;
    int used;
    char pad[0x1C];
    void *pool;
};
extern int lib_strcasecmp(int, int);
extern void FUN_0017cc70(void *, void *);

int FUN_0038b7c8(struct H *h, struct K *k)
{
    struct N *prev = 0;
    unsigned idx = k->vt[1].fn((char *)k + k->vt[1].delta) % h->count;
    struct N *n = h->tbl[idx];
    if (n) {
        do {
            if (lib_strcasecmp(n->key, k->key) == 0) {
                if (prev) {
                    prev->next = n->next;
                    FUN_0017cc70(h->pool, n);
                } else {
                    h->tbl[idx] = n->next;
                    FUN_0017cc70(h->pool, n);
                }
                h->used--;
                return 1;
            }
            prev = n;
            n = n->next;
        } while (n);
    }
    return 0;
}
