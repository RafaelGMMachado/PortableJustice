/* FUN_0039eed0: dispara na VU0 o microprograma do buffer atual (0x520 ou 0x6F0) e troca o buffer. */
#include "../include/common.h"

asm(".extern D_003F9E98, 4");
extern s32 D_003F9E98;

#ifdef __mips__
#define CALLMS(a) asm volatile("vcallms " #a)
#else
/* Os microprogramas da VU0 ainda nao tem versao nativa: fora do EE a chamada vai para um simbolo que
 * nao existe, para o port parar na ligacao em vez de errar calado. */
extern void FUN_0039eed0_vu0_sem_versao_nativa(s32 addr);
#define CALLMS(a) FUN_0039eed0_vu0_sem_versao_nativa(a)
#endif

void FUN_0039eed0(void)
{
    if (D_003F9E98 == 0) {
        CALLMS(0x520);
    } else {
        CALLMS(0x6F0);
    }
    D_003F9E98 = D_003F9E98 == 0;
}
