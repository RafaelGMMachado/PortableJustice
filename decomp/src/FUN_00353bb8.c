#include "../include/common.h"

/* DIntr do SDK: desliga as interrupções e devolve se estavam ligadas (bit EIE do Status). */
s32 FUN_00353bb8(void) {
#ifdef __mips__
    s32 eie, res, st;

    __asm__ volatile("mfc0 %0,$12" : "=r"(eie));
    eie &= 0x10000;
    if (eie) {
        res = eie != 0;
        __asm__(".p2align 3");
    again:
        __asm__ volatile("di\n\tsync.p\n\tmfc0 %0,$12" : "=r"(st));
        st &= 0x10000;
        if (st)
            goto again;
        return res;
    }
    /* res = 0; em asm porque o cc1 propagaria o zero direto para $v0 */
    __asm__ volatile("move %0,$0" : "=r"(res));
    __asm__ volatile("");
    return res;
#else
    return 0; /* fora do EE não há interrupção para mascarar */
#endif
}
