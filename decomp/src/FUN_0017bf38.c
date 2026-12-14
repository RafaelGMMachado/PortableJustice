#include "../include/common.h"

/* Heap do jogo (lista livre + lista usada). Nomes de campos são hipóteses. */
typedef struct Node {
    s32 type;          /* 0x00 */
    u32 addr;          /* 0x04 */
    s32 size;          /* 0x08 */
    struct Node *next; /* 0x0C */
    struct Node *prev; /* 0x10 */
    char *name;        /* 0x14 */
    u32 magic;         /* 0x18 */
} Node;

typedef struct Heap Heap;

extern char D_003F7CA0[];
extern void FUN_0017c138(Heap *, Node *, Node **, s32 *);
extern void FUN_0017c160(Heap *, Node *, Node *, Node **, s32 *);
extern void FUN_0017c1a0(Heap *, Node *, Node **, s32 *);

static inline void node_init(Node *n)
{
    n->type = 1;
    n->addr = 0;
    n->size = 0;
    n->next = 0;
    n->prev = 0;
    n->name = D_003F7CA0;
    n->magic = 0xABCDEF0;
}

/* Ordena a lista por endereço (ordenação por inserção com um nó sentinela). */
void FUN_0017bf38(Heap *heap, Node **list)
{
    Node head;
    s32 count;
    s32 *pcount = &count;
    Node *node;
    Node *pos;
    Node *next;

    count = 0;
    node_init(&head);
    FUN_0017c138(heap, &head, list, pcount);
    for (node = (*list)->next->next; node != 0; node = next) {
        pos = node;
        next = node->next;
        while (node->addr < pos->prev->addr)
            pos = pos->prev;
        if (node != pos) {
            FUN_0017c1a0(heap, node, list, pcount);
            FUN_0017c160(heap, node, pos->prev, list, pcount);
        }
    }
    *list = (*list)->next;
    (*list)->prev = 0;
}
