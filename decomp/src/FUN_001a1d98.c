#include "../include/function_names.h"
#include "../include/common.h"

struct Part {
    char name[0x18];
    s32 size;
    s32 x1c;
    s32 used;
    s32 x24;
    s32 x28;
    s32 x2c;
    s32 count;
};
struct Heap {
    char name[0x18];
    s32 size;
    s32 x1c;
    s32 used;
    s32 x20;
    s32 free;
    char p2c[0x18];
    struct Part parts[8];
    s32 count;
};
extern struct Heap D_0069ACD0[];
extern char D_003D31E0[];
extern char D_003D3220[];
void debug_print(s32, void *, ...);

void FUN_001a1d98(s32 n)
{
    struct Heap *h = &D_0069ACD0[n];
    s32 i;

    debug_print(8, D_003D31E0, h->name, h->size >> 10, h->used >> 10, h->x20, h->free >> 10);
    for (i = 0; i < h->count; i++)
        debug_print(8, D_003D3220, i, h->parts[i].name, h->parts[i].size >> 10, h->parts[i].used >> 10,
                     h->parts[i].count);
}
