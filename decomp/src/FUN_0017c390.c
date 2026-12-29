#include "../include/function_names.h"
asm(".extern D_003F7CB0, 4");
#include "../include/common.h"

/* FUN_0017c390: malloc global: gancho externo, senao o primeiro heap de bloco fixo que comporta o pedido, senao o
   heap geral. Nomes sao hipoteses. */

typedef struct Heap {
    char pad0[0xC];
    u32 blockSize;
    char rest[0x38];
} Heap;

typedef struct Hooks {
    void *(*alloc)(u32, char *);
} Hooks;

extern Hooks *D_003FAEEC;
extern s32 D_003F7CB0;
extern Heap D_005CE3C0[];
extern Heap D_005CE6D8;
extern void *FUN_0017cbf8(Heap *);
extern void *FUN_0017b670(Heap *, u32, char *, s32);

static inline u32 bsize(Heap *h) { return h->blockSize; }

void *heap_alloc(u32 size, char *name, s32 flag)
{
    char pad[16]; /* sem uso: o original reserva 16 bytes a mais no quadro */
    s32 i;

    if (size == 0) {
        return 0;
    }
    if (D_003FAEEC != 0) {
        return D_003FAEEC->alloc(size, name);
    }
    for (i = 0; i < D_003F7CB0; i++) {
        if (bsize(&D_005CE3C0[i]) >= size) {
            return FUN_0017cbf8(&D_005CE3C0[i]);
        }
    }
    return FUN_0017b670(&D_005CE6D8, size, name, flag);
}
