/* FUN_0039ee80: carrega dois vertices (posicao atual e anterior) em vf5..vf8, entrada do microprograma 0x420 da VU0. */
#include "../include/function_names.h"
#include "../include/common.h"

/* Vertice de 0x30 bytes da malha do pano: posicao atual e, em 0x10, a anterior. */
typedef struct Vtx { u8 b[0x30]; } Vtx;

#ifndef __mips__
/* Os registradores da VU0 ainda nao tem versao nativa: fora do EE a chamada vai para um simbolo que
 * nao existe, para o port parar na ligacao em vez de errar calado. */
extern void FUN_0039ee80_vu0_sem_versao_nativa(Vtx *, Vtx *);
#endif

void vu0_load_morph_pair_b(Vtx *a, Vtx *b)
{
#ifdef __mips__
    asm volatile(
        "lqc2 $vf5, 0x0(%0)\n"
        "lqc2 $vf6, 0x0(%1)\n"
        "lqc2 $vf7, 0x10(%0)\n"
        "lqc2 $vf8, 0x10(%1)\n"
        : : "r"(a), "r"(b) : "memory");
#else
    FUN_0039ee80_vu0_sem_versao_nativa(a, b);
#endif
}
