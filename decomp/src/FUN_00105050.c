#include "../include/common.h"

struct Owner { s32 x0; struct Node *node; char p8[0x14]; u16 flags; };
struct Node {
    s32 x0;
    s32 x4;
    s32 time;
    struct Node *prev;
    struct Node *next;
    struct Owner *owner;
    s32 x18;
    s32 x1c;
    s32 x20;
    s32 x24;
};
struct Ref { struct Node *p; };
extern struct Ref D_003FA904;
extern struct Ref D_003FA908;

static inline void append(struct Node *n)
{
    n->prev = D_003FA904.p;
    D_003FA904.p->next = n;
    D_003FA904.p = n;
    n->next = 0;
}

struct Node *FUN_00105050(void)
{
    struct Node *p;

    while (D_003FA908.p->owner && (D_003FA908.p->owner->flags & 0x4800)) {
        struct Node *n = D_003FA908.p;
        if (n->next) {
            if (n->prev)
                n->prev->next = n->next;
            else
                D_003FA908.p = n->next;
            n->next->prev = n->prev;
            append(n);
        }
    }
    p = D_003FA908.p;
    D_003FA908.p = p->next;
    D_003FA908.p->prev = 0;
    if (p->owner)
        p->owner->node = 0;
    append(p);
    p->time = 0xF4240;
    p->x20 = 0;
    p->x24 = 0;
    p->owner = 0;
    return p;
}
