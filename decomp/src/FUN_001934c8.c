/* FUN_001934c8: insere o no na lista ordenada por chave. Nomes sao hipoteses. */
#include "../include/common.h"

typedef struct Node Node;
struct Node { s32 key; u8 p4[0x14]; Node *prev; Node *next; };
typedef struct List { u8 p0[0x24]; Node *head; } List;

void FUN_001934c8(List *self, Node *n) {
    Node *head = self->head;

    if (!head) {
        self->head = n;
        n->next = 0;
        self->head->prev = 0;
    } else {
        Node *cur = head;
        Node *prev = 0;

        do {
            if (n->key > cur->key) {
                prev = cur;
                cur = cur->next;
            } else {
                if (prev) {
                    prev->next = n;
                    n->next = cur;
                } else {
                    self->head = n;
                    n->next = head;
                }
                return;
            }
        } while (cur);
        prev->next = n;
    }
}
