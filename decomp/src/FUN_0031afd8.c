/* FUN_0031afd8: carrega os quatro primeiros vertices em vf1..vf4, passa a base e o passo da saida em
 * vi15 e vi2 e dispara o microprograma 0xA88 da VU0. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Vtx { char raw[0x30]; } Vtx;

#ifndef __mips__
/* O microprograma da VU0 ainda nao tem versao nativa: fora do EE a chamada vai para um simbolo que
 * nao existe, para o port parar na ligacao em vez de errar calado. */
extern void FUN_0031afd8_vu0_sem_versao_nativa(Vtx *, Vtx *, Vtx *, Vtx *, s32, s32);
#endif

void vu0_start_strip(Vtx *a, Vtx *b, Vtx *c, Vtx *d, s32 base, s32 stride)
{
#ifdef __mips__
    asm volatile(
        "ctc2.i %5, $vi2\n"
        "lqc2 $vf1, 0x0(%0)\n"
        "ctc2 %4, $vi15\n"
        "lqc2 $vf2, 0x0(%1)\n"
        "lqc2 $vf3, 0x0(%2)\n"
        "lqc2 $vf4, 0x0(%3)\n"
        "vcallms 0xA88\n"
        : : "r"(a), "r"(b), "r"(c), "r"(d), "r"(base), "r"(stride) : "memory");
#else
    FUN_0031afd8_vu0_sem_versao_nativa(a, b, c, d, base, stride);
#endif
}
