/* Percorre os blocos de um pool e chama `callback` em cada elemento ocupado (fora da lista livre). */
typedef unsigned char u8;
typedef int s32;

typedef struct FreeNode {
    struct FreeNode *next;
} FreeNode;

typedef struct Block {
    struct Block *next;     /* 0x00 */
    u8 *data;               /* 0x04 */
} Block;

typedef struct {
    Block *blocks;          /* 0x00 */
    FreeNode *free;         /* 0x04 */
    s32 count;              /* 0x08 */
    s32 size;               /* 0x0C */
} Pool;

extern FreeNode *FUN_0017d1b0(Pool *pool, void *element, FreeNode *free);

void FUN_0017d1e8(Pool *pool, s32 (*callback)(void *element, Block *block))
{
    Block *block;
    s32 total = pool->size * pool->count;
    FreeNode *free = pool->free;
    u8 *p;

    for (block = pool->blocks; block != 0; block = block->next) {
        for (p = block->data; p < block->data + total; p += pool->size) {
            FreeNode *found = FUN_0017d1b0(pool, p, free);

            if (found == 0) {
                if (!callback(p, block))
                    return;
            } else if (found == free) {
                free = free->next;
            }
        }
    }
}
