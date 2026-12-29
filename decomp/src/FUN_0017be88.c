#include "../include/common.h"

typedef struct Block {
    s32 f0;
    s32 f4;
    u32 size;
    struct Block *next;
} Block;

/* Menor bloco livre com pelo menos `size` bytes (para no tamanho exato). */
Block *FUN_0017be88(Block **list, u32 size) {
    Block *b;
    Block *best = 0;

    for (b = *list; b != 0; b = b->next) {
        if (b->size > size) {
            if (best == 0 || b->size < best->size)
                best = b;
        } else if (b->size == size) {
            best = b;
            break;
        }
    }
    return best;
}
