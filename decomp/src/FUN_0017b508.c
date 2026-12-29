#include "../include/function_names.h"
#include "../include/common.h"

/* Heap do jogo (lista livre + lista usada). Nomes de campos sao hipoteses. */
typedef struct Node {
    s32 type;          /* 0x00 */
    u32 addr;          /* 0x04 */
    s32 size;          /* 0x08 */
    struct Node *next; /* 0x0C */
    struct Node *prev; /* 0x10 */
    const char *name;  /* 0x14 */
    u32 magic;         /* 0x18 */
} Node;

typedef struct Heap {
    Node *freeList;   /* 0x00 */
    Node *usedList;   /* 0x04 */
    s32 freeCount;    /* 0x08 */
    s32 usedCount;    /* 0x0C */
    u32 base;         /* 0x10 */
    s32 size;         /* 0x14 */
    s32 freeBytes;    /* 0x18 */
    u32 minSize;      /* 0x1C */
    u32 align;        /* 0x20 */
    s32 headerSize;   /* 0x24 */
    s32 maxFree;      /* 0x28 */
} Heap;

extern const char D_003F7CA0[];
extern const char D_003D1058[];
extern void FUN_0017b640(Heap *heap);
extern void FUN_0017c138(Heap *heap, Node *node, Node **list, s32 *count);

static inline u32 round_up(u32 v, u32 a)
{
    v--;
    v += a;
    return v / a * a;
}

static inline void node_init(Node *dst, s32 type, u32 addr, s32 size)
{
    Node n;

    n.type = type;
    n.addr = addr;
    n.size = size;
    n.next = 0;
    n.prev = 0;
    n.name = D_003F7CA0;
    n.magic = 0xABCDEF0;
    *dst = n;
}

void heap_init(Heap *heap, u32 base, s32 size, u32 align, s32 maxFree, u32 minSize)
{
    Node *node;

    FUN_0017b640(heap);
    heap->base = base;
    heap->size = size;
    heap->freeBytes = size;
    heap->align = align;
    heap->headerSize = round_up(sizeof(Node), align);
    heap->maxFree = maxFree;
    heap->minSize = minSize;
    node = (Node *)(__SIZE_TYPE__)round_up(base, align);
    node_init(node, 1, (u32)(__SIZE_TYPE__)node + heap->headerSize, size - heap->headerSize);
    node->name = D_003D1058;
    FUN_0017c138(heap, node, &heap->freeList, &heap->freeCount);
}
