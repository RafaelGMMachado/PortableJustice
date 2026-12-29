/* FUN_0032fa88: libera todos os nos da lista. Nomes sao hipoteses. */
#include "../include/common.h"

typedef struct Node Node;
struct Node { void *obj; u8 p4[0x44]; Node *next; };
typedef struct List { Node *head; } List;

extern void FUN_0032fb00(List *);
extern void FUN_0032a900(void *, s32);
extern void FUN_0017c7e8(Node *);

void FUN_0032fa88(List *self) {
    Node *n;
    Node *next;

    FUN_0032fb00(self);
    next = self->head;
    if (next) {
        do {
            n = next;
            asm("" : "=r"(n) : "0"(n));
            next = n->next;
            if (n->obj) {
                FUN_0032a900(n->obj, 3);
            }
            n->obj = 0;
            FUN_0017c7e8(n);
        } while (next);
    }
    self->head = 0;
}
