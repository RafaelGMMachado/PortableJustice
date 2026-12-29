#include "../include/common.h"

typedef struct {
    s32 f0;
    u16 id;
} Item;

typedef struct Node {
    Item *item;
    struct Node *next;
} Node;

extern void *FUN_0017c778(u32);

void FUN_003282c8(Node **list, Item *item) {
    Node *n = FUN_0017c778(sizeof(Node));
    Node *old = *list;

    *list = n;
    n->item = item;
    n->next = old;
}
