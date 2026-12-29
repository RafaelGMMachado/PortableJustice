#include "../include/common.h"

struct Obj;
struct Node {
    struct Obj *obj;
    int arg;
    int pad8;
    struct Node *next;
};
struct Obj {
    char pad0[0x58];
    u16 u58;
    u16 u5A;
    char pad5C[4];
    int state;              /* 0x60 */
    char pad64[0xC];
    s64 u70;
    char pad78[0x10];
    struct Node *children;  /* 0x88 */
    char pad8C[8];
    void *owner;            /* 0x94 */
    char pad98[0x18];
    int fB0;
    char padB4[4];
    char list[4];           /* 0xB8 */
};

extern void FUN_0033b238(void *p);
extern void FUN_0017c7e8(void *p);
extern void FUN_0033f8d0(void *p);
extern void FUN_003285b0(struct Obj *o);

void FUN_00335160(struct Obj *o)
{
    struct Node *n;

    o->state = 1;
    o->u58 = 0;
    o->u5A = 0;
    o->u70 = 0;
    o->fB0 = 0;
    if (o->owner) {
        FUN_0033b238(o->owner);
        FUN_0017c7e8(o->owner);
        o->owner = 0;
    }
    for (n = o->children; n; n = n->next) {
        FUN_00335160(n->obj);
    }
    FUN_0033f8d0(o->list);
    FUN_003285b0(o);
}
