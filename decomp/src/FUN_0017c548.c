#include "../include/function_names.h"
asm(".extern D_003F7CB0, 4");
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

typedef struct Hooks {
    void *a;
    void *b;
    void (*release)(void *);
} Hooks;

extern Hooks *D_003FAEEC;
extern s32 D_003F7CB0;       /* número de heaps de bloco fixo */
extern Heap D_005CE3C0[];    /* heaps de bloco fixo */
extern Heap D_005CE6D8;      /* heap geral */
extern s32 FUN_0017cd00(Heap *, void *);  /* o ponteiro é deste heap? */
extern void FUN_0017cc70(Heap *, void *); /* devolve o bloco */
extern void FUN_0017b880(Heap *, u8 *);

/* free global: gancho externo, senão o heap de bloco fixo dono do ponteiro, senão o heap geral. */
void heap_release(u8 *ptr)
{
    char pad[16]; /* sem uso: o original reserva 16 bytes a mais no quadro */
    s32 i;

    if (ptr == 0)
        return;
    if (D_003FAEEC != 0) {
        D_003FAEEC->release(ptr);
        return;
    }
    for (i = 0; i < D_003F7CB0; i++) {
        Heap *heap = &D_005CE3C0[i];
        if (FUN_0017cd00(heap, ptr)) {
            FUN_0017cc70(heap, ptr);
            return;
        }
    }
    FUN_0017b880(&D_005CE6D8, ptr);
}
