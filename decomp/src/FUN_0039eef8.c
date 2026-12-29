/* FUN_0039eef8: comeca uma fita de vertices: volta ao buffer 0, carrega o vetor do observador em vf25 e o
 * primeiro trio de vertices nos dois buffers (vf26..vf28 e vf29..vf31). Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Vtx { s32 q[12]; } Vtx;
typedef struct V3 { f32 x, y, z; } V3;
typedef struct V4 { f32 x, y, z, w; } V4 __attribute__((aligned(16)));

asm(".extern D_003F9E98, 4");
extern s32 D_003F9E98;

#ifndef __mips__
/* Os registradores da VU0 ainda nao tem versao nativa: fora do EE a chamada vai para um simbolo que
 * nao existe, para o port parar na ligacao em vez de errar calado. */
extern void FUN_0039eef8_vu0_sem_versao_nativa(V4 *, Vtx *, Vtx *, Vtx *);
#endif

void vu0_begin_strip(void *m, Vtx *a, Vtx *b, Vtx *c)
{
    V3 *v = m;
    V4 t;

    t.y = v->y;
    t.x = v->x;
    t.z = v->z;
    D_003F9E98 = 0;
#ifdef __mips__
    asm volatile(
        "lqc2 $vf25, 0x0(%0)\n"
        "lqc2 $vf26, 0x0(%1)\n"
        "lqc2 $vf27, 0x0(%2)\n"
        "lqc2 $vf28, 0x0(%3)\n"
        "lqc2 $vf29, 0x0(%1)\n"
        "lqc2 $vf30, 0x0(%2)\n"
        "lqc2 $vf31, 0x0(%3)\n"
        : : "r"(&t), "r"(a), "r"(b), "r"(c) : "memory");
#else
    FUN_0039eef8_vu0_sem_versao_nativa(&t, a, b, c);
#endif
}
