#include "../include/common.h"

/* EIntr do SDK: liga as interrupções e devolve se já estavam ligadas (bit EIE do Status). */
s32 FUN_00353c08(void) {
    s32 eie;

#ifdef __mips__
    __asm__ volatile("mfc0 %0,$12" : "=r"(eie));
    eie &= 0x10000;
    __asm__ volatile("ei");
#else
    eie = 0x10000; /* fora do EE não há interrupção para mascarar */
#endif
    return eie != 0;
}
