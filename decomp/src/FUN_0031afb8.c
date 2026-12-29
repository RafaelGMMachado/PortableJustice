/* FUN_0031afb8: grava uma matriz de grupo na memoria da VU0 a partir do endereco `reg` (microprograma 0x8C8). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Mtx { char raw[0x30]; } Mtx;

#ifndef __mips__
/* O microprograma da VU0 ainda nao tem versao nativa: fora do EE a chamada vai para um simbolo que
 * nao existe, para o port parar na ligacao em vez de errar calado. */
extern void FUN_0031afb8_vu0_sem_versao_nativa(Mtx *, s32);
#endif

void vu0_store_group_matrix(Mtx *m, s32 reg)
{
#ifdef __mips__
    asm volatile(
        "ctc2.i %1, $vi2\n"
        "lqc2 $vf1, 0x0(%0)\n"
        "lqc2 $vf2, 0x10(%0)\n"
        "lqc2 $vf3, 0x20(%0)\n"
        "vcallms 0x8C8\n"
        : : "r"(m), "r"(reg) : "memory");
#else
    FUN_0031afb8_vu0_sem_versao_nativa(m, reg);
#endif
}
