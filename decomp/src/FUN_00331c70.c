#include "../include/function_names.h"
struct Obj;
struct Item {
    int type;
    unsigned short id;
};
struct Quad {
    float f0, f4, f8, fC;
};
struct Info {
    char pad[0x18];
    struct Quad q;       /* 0x18 */
    int use;             /* 0x28 */
};
struct Node {
    struct Obj *obj;
    struct Node *next;
};
struct L {
    char pad[0xBC];
    struct Info *info;   /* 0xBC */
    int padC0;
    struct Node *head;   /* 0xC4 */
};

asm(".extern D_003FA220, 4");
extern int D_003FA220;
extern char D_003ED8F0[];
extern char D_003ED930[];
extern void *FUN_0017c778(int size);
extern struct Obj *FTextField_construct(void *self, int id);
extern void FUN_0033dad0(struct Obj *d, struct Item *s);
extern void FUN_00327af8(struct Obj *o, float a, float b, float c, float d);
extern void debug_print(int level, const char *msg);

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
    D_003FA220++;
}

struct Obj *FUN_00331c70(struct L *l, struct Item *item)
{
    struct Obj *o = 0;
    struct Node *n = FUN_0017c778(sizeof(struct Node));

    if (n) {
        o = FTextField_construct(FUN_0017c778(0xA8), item->id);
        if (o) {
            struct Node *h;

            FUN_0033dad0(o, item);
            if (l->info && l->info->use) {
                struct Quad *q = &l->info->q;

                FUN_00327af8(o, q->f0, q->f8, q->f4, q->fC);
            }
            h = l->head;
            n->obj = o;
            n->next = 0;
            append(l, n, h);
        } else {
            debug_print(0x40000, D_003ED8F0);
        }
    } else {
        debug_print(0x40000, D_003ED930);
    }
    return o;
}
