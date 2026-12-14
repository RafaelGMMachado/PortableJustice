struct N { struct N *next; unsigned int base; };
struct O { struct N *head; int f4; int a; int b; };

int FUN_0017cd00(struct O *o, unsigned int p)
{
    int size = o->b * o->a;
    struct N *n = o->head;
    int in;
    unsigned int base;

    if (n != 0) {
    again:
        base = n->base;
        in = 0;
        if (p >= base) {
            in = p < base + size;
        }
        if (in != 0)
            return 1;
        n = n->next;
        if (n != 0)
            goto again;
    }
    return 0;
}
