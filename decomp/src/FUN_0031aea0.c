/* FUN_0031aea0: carrega as 4 linhas da matriz 4x3 em vf28..vf31, com as constantes de conversao em vf27 e 1.0
 * em vf26. Os inicializadores agregados reproduzem os temporarios do construtor do g++ (monta em sp+K e copia
 * por lq/sq). Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V4 { f32 x, y, z, w; } V4 __attribute__((aligned(16)));
typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mtx { V3 r[4]; } Mtx;

#ifndef __mips__
/* Os registradores da VU0 ainda nao tem versao nativa: fora do EE a chamada vai para um simbolo que
 * nao existe, para o port parar na ligacao em vez de errar calado. */
extern void FUN_0031aea0_vu0_sem_versao_nativa(V4 *, V4 *, V4 *, V4 *, V4 *, V4 *);
#endif

void vu0_load_matrix(Mtx *m)
{
    V4 k = { 0.5f, -0.5f, 1.5f, 1598029824.0f };
    V4 r0 = { m->r[0].x, m->r[0].y, m->r[0].z, 0.0f };
    V4 r1 = { m->r[1].x, m->r[1].y, m->r[1].z, 0.0f };
    V4 r2 = { m->r[2].x, m->r[2].y, m->r[2].z, 0.0f };
    V4 r3 = { m->r[3].x, m->r[3].y, m->r[3].z, 0.0f };
    V4 one;

    one.w = 1.0f;
    one.z = 1.0f;
    one.y = 1.0f;
    one.x = 1.0f;

#ifdef __mips__
    asm volatile(
        "lqc2 $vf27, 0(%0)\n"
        "lqc2 $vf28, 0(%1)\n"
        "lqc2 $vf29, 0(%2)\n"
        "lqc2 $vf30, 0(%3)\n"
        "lqc2 $vf31, 0(%4)\n"
        "lqc2 $vf26, 0(%5)\n"
        : : "r"(&k), "r"(&r0), "r"(&r1), "r"(&r2), "r"(&r3), "r"(&one));
#else
    FUN_0031aea0_vu0_sem_versao_nativa(&k, &r0, &r1, &r2, &r3, &one);
#endif
}
