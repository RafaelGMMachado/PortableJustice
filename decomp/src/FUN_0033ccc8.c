#include "../include/common.h"

/* Para cada no da lista em +0x78 chama FUN_0033cb80 (hipotese). */
struct Node__FUN_0033ccc8 {
    char p0[0x40];
    struct Node__FUN_0033ccc8 *next;
};
struct Obj__FUN_0033ccc8 {
    char p0[0x78];
    struct Node__FUN_0033ccc8 *head;
};
extern void FUN_0033cb80(struct Obj__FUN_0033ccc8 *o, struct Node__FUN_0033ccc8 *n, s32 a, s32 b);

void FUN_0033ccc8(struct Obj__FUN_0033ccc8 *o, s32 a, s32 b)
{
    struct Node__FUN_0033ccc8 *n;

    for (n = o->head; n != 0; n = n->next)
        FUN_0033cb80(o, n, a, b);
}
