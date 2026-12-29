/* Muda o tamanho de um bloco no lugar, separando a sobra (no fim ou no comeco, conforme flag). Nomes sao hipoteses. */
#include "../include/common.h"

typedef struct Node {
    s32 type;
    u8 *addr;
    s32 size;
    struct Node *next;
    struct Node *prev;
    char *name;
    u32 magic;
} Node;

typedef struct Heap {
    Node *freeList;
    Node *usedList;
    s32 freeCount;
    s32 usedCount;
    u8 pad10[8];
    s32 freeBytes;
    u32 minSize;
    u32 align;
    s32 headerSize;
} Heap;

extern char D_003F7CA0[];
extern char D_003F7CA8[];
void FUN_0017c1f8(Heap *heap, Node *node);
void FUN_0017c138(Heap *heap, Node *node, Node **list, s32 *count);

static inline u32 *umax(u32 *a, u32 *b)
{
    return *b < *a ? a : b;
}

static inline void node_init(Node *dst, s32 type, u8 *addr, s32 size)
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

u8 *FUN_0017b938(Heap *heap, u8 *ptr, u32 size, s32 flag)
{
    u32 n;
    Node *node;
    u32 rem;

    {
        u32 m = *umax(&size, &heap->minSize) - 1;
        m += heap->align;
        size = m / heap->align * heap->align;
    }
    node = (Node *)(ptr - heap->headerSize);
    asm("" : "=r"(node) : "0"(node));
    FUN_0017c1f8(heap, node);
    if (size + heap->headerSize < node->size) {
        rem = node->size - size - heap->headerSize;
        if (rem >= heap->minSize) {
            if (!flag) {
                Node *split = (Node *)(node->addr + size);

                node_init(split, node->type, node->addr + size + heap->headerSize, rem);
                split->name = node->name;
                node->size = size;
                if (split->type == 2) {
                    split->type = 3;
                    split->name = D_003F7CA8;
                    heap->freeBytes += split->size + heap->headerSize;
                }
                FUN_0017c138(heap, split, &heap->freeList, &heap->freeCount);
            } else {
                u8 *addr = node->addr + node->size - size - heap->headerSize;
                u32 extra = (__SIZE_TYPE__)addr % heap->align;
                Node *split = (Node *)(addr - extra);

                node_init(split, node->type, (u8 *)split + heap->headerSize, size + extra);
                split->name = node->name;
                node->size -= size + heap->headerSize + extra;
                node = split;
            }
            FUN_0017c1f8(heap, node);
        }
    }
    return node->addr;
}
