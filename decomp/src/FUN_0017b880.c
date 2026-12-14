#include "../include/common.h"

/* Heap do jogo (lista livre + lista usada). Nomes de campos são hipóteses. */
typedef struct Node {
    s32 type;          /* 0x00 */
    u32 addr;          /* 0x04 */
    s32 size;          /* 0x08 */
    struct Node *next; /* 0x0C */
    struct Node *prev; /* 0x10 */
    char *name;        /* 0x14 */
} Node;

typedef struct Heap {
    Node *freeList;   /* 0x00 */
    Node *usedList;   /* 0x04 */
    s32 freeCount;    /* 0x08 */
    s32 usedCount;    /* 0x0C */
    u8 pad10[8];
    s32 freeBytes;    /* 0x18 */
    u8 pad1C[8];
    s32 headerSize;   /* 0x24 */
    s32 maxFree;      /* 0x28 */
    u8 pad2C[0x1C];
} Heap;               /* 0x48 */

extern char D_003F7CA8[];
extern void FUN_0017c068(Heap *);
extern s32 FUN_0017c1f8(Heap *, Node *);
extern void FUN_0017c1a0(Heap *, Node *, Node **, s32 *); /* tira da lista */
extern void FUN_0017c138(Heap *, Node *, Node **, s32 *); /* põe na lista */

/* free no heap geral: junta os blocos se a lista livre encheu e move o bloco de "usado" para "livre". */
void FUN_0017b880(Heap *heap, u8 *ptr)
{
    Node *node;

    if (heap->freeCount >= heap->maxFree)
        FUN_0017c068(heap);
    node = (Node *)(ptr - heap->headerSize);
    FUN_0017c1f8(heap, node);
    node->type = 3;
    node->name = D_003F7CA8;
    FUN_0017c1a0(heap, node, &heap->usedList, &heap->usedCount);
    FUN_0017c138(heap, node, &heap->freeList, &heap->freeCount);
    heap->freeBytes += node->size + heap->headerSize;
}
