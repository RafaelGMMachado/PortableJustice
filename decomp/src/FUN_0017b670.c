/* Aloca um bloco do heap (com nova tentativa apos compactar; sem memoria: registra e trava). Nomes sao hipoteses. */
#include "../include/function_names.h"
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


extern char D_003D1068[];
extern char D_003D10C8[];
extern char D_003D10F8[];
Node *FUN_0017bee8(Heap *heap, u32 size);
Node *FUN_0017be88(Heap *heap, u32 size);
void FUN_0017c068(Heap *heap);
void FUN_0017c1f8(Heap *heap, Node *node);
u8 *FUN_0017b938(Heap *heap, u8 *ptr, u32 size, s32 flag);
void FUN_0017c1a0(Heap *heap, Node *node, Node **list, s32 *count);
void FUN_0017c138(Heap *heap, Node *node, Node **list, s32 *count);
void lib_memset(void *dst, s32 value, u32 n);
s32 FUN_0017be58(Heap *heap);
void debug_print(s32 level, char *fmt, ...);
void FUN_0017c690(s32 a, s32 b);
s32 FUN_0017b4e0(void);
void FUN_00350a48(char *fmt, ...);

static inline u32 *umax(u32 *a, u32 *b)
{
    return *b < *a ? a : b;
}

u8 *FUN_0017b670(Heap *heap, u32 size, char *name, s32 flag)
{
    Node *node;
    s32 tries = 0;

    {
        u32 m = *umax(&size, &heap->minSize) - 1;
        m += heap->align;
        size = m / heap->align * heap->align;
    }
    do {
        if (flag) {
            node = FUN_0017bee8(heap, size);
        } else {
            node = FUN_0017be88(heap, size);
        }
        if (node == 0) {
            if (tries == 0) {
                FUN_0017c068(heap);
            }
            tries++;
        } else {
            FUN_0017c1f8(heap, node);
            if (size < node->size) {
                node = (Node *)(FUN_0017b938(heap, node->addr, size, flag) - heap->headerSize);
            }
            FUN_0017c1a0(heap, node, &heap->freeList, &heap->freeCount);
            FUN_0017c138(heap, node, &heap->usedList, &heap->usedCount);
            lib_memset(node->addr, 0, node->size);
            node->name = name;
            node->type = 2;
            heap->freeBytes -= node->size + heap->headerSize;
            return node->addr;
        }
    } while (tries < 2);
    debug_print(0x20, D_003D1068, size, name, FUN_0017be58(heap));
    debug_print(0x20, D_003D10C8);
    FUN_0017c690(0, 0);
    debug_print(0x20, D_003D1068, size, name, FUN_0017be58(heap));
    FUN_00350a48(D_003D10F8, size, FUN_0017b4e0(), FUN_0017be58(heap));
    *(u8 *)0 = 0;
    return 0;
}
