#include "../include/function_names.h"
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

extern char D_003D1560[];
extern void debug_print(s32, char *, ...);
extern void FUN_0017bf38(Heap *, Node **);
extern void FUN_0017c1a0(Heap *, Node *, Node **, s32 *);

/* Junta blocos livres vizinhos (depois de FUN_0017bf38 reordenar a lista livre). */
void FUN_0017c068(Heap *heap)
{
    Node *node;
    Node *next;
    Node *prev;

    if (heap->freeList == 0) {
        debug_print(0x20, D_003D1560);
        return;
    }
    FUN_0017bf38(heap, &heap->freeList);
    for (node = heap->freeList; node != 0; node = node->next) {
        next = node->next;
        while (next != 0) {
            if (next->addr - node->addr == node->size + heap->headerSize) {
                prev = next->prev;
                node->size += next->size + heap->headerSize;
                FUN_0017c1a0(heap, next, &heap->freeList, &heap->freeCount);
                /* Braços iguais de propósito: assim `prev` vai para s2 como no original; o compilador
                   funde os dois depois da alocação de registradores, sem gerar o teste. */
                if (node != 0)
                    next = prev->next;
                else
                    next = prev->next;
            } else
                break;
        }
    }
}
