struct Node {
    void *obj;
    int arg;
    unsigned short id;
    struct Node *next;
};
struct L {
    char pad[0x88];
    struct Node *head;
};
struct Obj {
    char pad[0xBC];
    int fBC;
};
asm(".extern D_003FA21C, 4");
extern int D_003FA21C;
extern struct Node *FUN_0017c778(int size);

static inline void append(struct L *l, struct Node *n, struct Node *h)
{
    if (!h) {
        l->head = n;
    } else {
        struct Node *p;

        for (p = h; p->next; p = p->next) {
        }
        p->next = n;
    }
    D_003FA21C++;
}

void FUN_00331868(struct L *l, struct Obj *obj, int arg, unsigned short id)
{
    struct Node *n;

    if (obj->fBC) {
        n = FUN_0017c778(sizeof(struct Node));
        if (n) {
            struct Node *h = l->head;

            n->obj = obj;
            n->arg = arg;
            n->id = id;
            n->next = 0;
            append(l, n, h);
        }
    }
}
