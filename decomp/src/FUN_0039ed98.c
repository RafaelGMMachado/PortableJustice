/* FUN_0039ed98: carrega um vetor e as 4 linhas de uma matriz 4x3 em vf27..vf31 (a 4a linha repete o y em z, como no jogo).
 * O inicializador agregado das linhas reproduz o temporario do construtor do g++ (monta em sp+K e copia por lq/sq). */
#include "../include/function_names.h"
typedef float f32;

typedef struct V4 { f32 x, y, z, w; } V4 __attribute__((aligned(16)));
typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mtx { V3 r[4]; } Mtx;

void vu0_load_vector_and_matrix(Mtx *m, f32 a, f32 b, f32 c, f32 d)
{

    V4 v = { a, c, b, d };
    {
        V4 r0 = { m->r[0].x, m->r[0].y, m->r[0].z, 0.0f };
        V4 r1 = { m->r[1].x, m->r[1].y, m->r[1].z, 0.0f };
        V4 r2 = { m->r[2].x, m->r[2].y, m->r[2].z, 0.0f };
        V4 r3 = { m->r[3].x, m->r[3].y, m->r[3].y, 0.0f };

        asm volatile(
            "lqc2 $vf27, 0(%0)\n"
            "lqc2 $vf28, 0(%1)\n"
            "lqc2 $vf29, 0(%2)\n"
            "lqc2 $vf30, 0(%3)\n"
            "lqc2 $vf31, 0(%4)\n"
            : : "r"(&v), "r"(&r0), "r"(&r1), "r"(&r2), "r"(&r3));
    }
}
