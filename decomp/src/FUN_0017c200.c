/* Procura em qual heap está o ponteiro e devolve o resultado. Nomes são hipóteses. */
typedef int s32;
typedef unsigned char u8;

typedef struct Heap {
    u8 pad00[0xC];
    s32 usedCount;    /* 0x0C */
    u8 pad10[0x38];
} Heap;               /* 0x48 */

asm(".extern D_003F7CB0, 4");
extern s32 D_003F7CB0;
extern Heap D_005CE3C0[];
extern char D_005CE6D8[];
extern s32 FUN_0017cd00(Heap *heap, void *ptr);
extern s32 FUN_0017bb98(char *pool, void *ptr);

s32 FUN_0017c200(void *ptr)
{
    s32 i;

    if (ptr == 0)
        return 0;
    for (i = 0; i < D_003F7CB0; i++) {
        Heap *heap = &D_005CE3C0[i];

        if (FUN_0017cd00(heap, ptr) != 0)
            return heap->usedCount;
    }
    return FUN_0017bb98(D_005CE6D8, ptr);
}
