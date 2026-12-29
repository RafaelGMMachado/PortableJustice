#include "../include/common.h"

typedef struct {
    s32 f0;
    u16 id;
} Item;

typedef struct Node {
    Item *item;
    struct Node *next;
} Node;

Item *FUN_00328310(Node **list, u16 id) {
    Node *n;

    for (n = *list; n != 0; n = n->next) {
        if (id == n->item->id) {
            return n->item;
        }
    }
    return 0;
}
