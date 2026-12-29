#include "../include/function_names.h"
#include "../include/ee_abi.h"
typedef int s32; typedef unsigned int u32;
asm(".extern D_003F7CD8, 4");
extern s32 D_003F7CD8;
typedef struct Obj { char pad0[0x48]; char *src; char pad4C[4]; s32 size; s32 count; } Obj;

#define REG(a) (*(volatile s32 *)(a))

static inline void xfer(s32 sadr, char *madr, s32 size) {
#ifndef __mips__
    /* No PC, a cópia do scratchpad para a memória é direta. */
    __builtin_memcpy(madr, EE_SCRATCHPAD(sadr), (size + 0xF) >> 4 << 4);
#else
    REG(0x1000E010) = 0x100;
    REG(0x1000D010) = (s32)madr;
    REG(0x1000D080) = sadr;
    REG(0x1000D020) = (size + 0xF) >> 4;
    asm volatile("sync");
    REG(0x1000D000) = 0x100;
    asm volatile("sync");
    if (!(REG(0x1000E010) & 0x100)) {
        do {
        } while (!(REG(0x1000E010) & 0x100));
    }
    asm volatile("sync.p");
#endif
}

void scratchpad_save(Obj *self) {
    char *src;
    s32 size;
    if (--self->count == 0) {
        src = self->src;
        if (src != 0) {
            size = self->size;
            if (size != 0) {
                xfer(D_003F7CD8, src, size);
            }
        }
    }
}
