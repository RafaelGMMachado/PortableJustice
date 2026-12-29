/* Relatorio de uso do heap no log: blocos usados, blocos livres e totais. Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef unsigned char u8;
typedef int s32;
typedef unsigned int u32;

typedef struct Block {
    s32 unk0;
    s32 addr;               /* 0x04 */
    s32 size;               /* 0x08 */
    struct Block *next;     /* 0x0C */
    s32 prev;
    const char *name;       /* 0x14 */
} Block;

typedef struct {
    Block *first;           /* 0x00 */
    Block *second;          /* 0x04 */
    u8 pad08[0xC];
    s32 total;              /* 0x14 */
    s32 free;               /* 0x18 */
} Heap;

extern const char D_003D1148[], D_003D1180[], D_003D11B8[], D_003D11D8[], D_003D11F8[], D_003D1230[], D_003D1268[];
extern void debug_print(s32 level, const char *fmt, ...);
extern u32 FUN_0017be58(Heap *heap);

void FUN_0017bbc8(Heap *heap)
{
    Block *b;
    s32 free, used;

    debug_print(32, D_003D1148);
    debug_print(32, D_003D1180);
    for (b = heap->first; b != 0; b = b->next)
        debug_print(32, D_003D11B8, b->addr, b->name, b->size);
    for (b = heap->second; b != 0; b = b->next)
        debug_print(32, D_003D11D8, b->addr, b->name, b->size);
    free = heap->free;
    used = heap->total - free;
    debug_print(32, D_003D11F8, heap->total, used, free, FUN_0017be58(heap));
    debug_print(32, D_003D1230);
    debug_print(32, D_003D1268);
}
