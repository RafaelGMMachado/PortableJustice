#include "../include/function_names.h"
#include "../include/common.h"

/* Prepara a animação: encadeia as duas listas livres, põe as matrizes na identidade e monta a tabela de potências. */
typedef struct Big {
    char pad0[12];
    struct Big *next;       /* 0x00c */
    struct Big *prev;       /* 0x010 */
    char pad14[3848];
} Big;
typedef struct Small {
    char pad0[1556];
    struct Small *next;     /* 0x614 */
    struct Small *prev;     /* 0x618 */
    char pad61C[4];
} Small;
typedef struct Pack {
    s32 f0;
    u32 tag;
    s16 count;
    char padA[6];
    s16 m[64][3][4];
} Pack;
typedef struct Tmp { s32 base; s32 pad[3]; } Tmp;

extern void *lib_memset(void *, s32, u32); /* memset */
extern f32 lib_powf(f32, f32);           /* powf */

extern Big D_003FCB00[165];
extern Small D_00498840[100];
extern Big *D_003FA904, *D_003FA908;
extern Small *D_003FA90C, *D_003FA910;
/* Vetor recuado em um elemento: big_antes[i] é D_003FCB00[i - 1]. No PS2 o endereço tem nome próprio no asm. */
#ifdef __mips__
extern Big big_antes[] asm("D_003FBBE4");
extern Small small_antes[] asm("D_00498220");
#else
#define big_antes (D_003FCB00 - 1)
#define small_antes (D_00498840 - 1)
#endif
extern Pack D_004BECC0;
extern s32 D_003FAA68;
extern f32 D_004BFB78[];

static inline s16 *at(s16 (*r)[4], s32 j, s32 k) { return &r[j][k]; }

void FUN_001080f0(void) {
    Tmp t;
    s16 (*m)[3][4];
    s32 i, a, b, n, j, k;

    lib_memset(D_003FCB00, 0, 0x9BD0C);
    D_003FA904 = &D_003FCB00[0];
    D_003FCB00[0].next = &D_003FCB00[1];
    for (i = 1; i < 164; i++) {
        D_003FCB00[i].next = &D_003FCB00[i + 1];
        D_003FCB00[i].prev = &big_antes[i];
    }
    D_003FCB00[i].prev = &big_antes[i];
    D_003FA908 = &D_003FCB00[i];

    lib_memset(D_00498840, 0, 0x26480);
    D_003FA90C = &D_00498840[0];
    D_00498840[0].next = &D_00498840[1];
    for (a = 1; a < 99; a++) {
        D_00498840[a].next = &D_00498840[a + 1];
        D_00498840[a].prev = &small_antes[a];
    }
    D_00498840[a].prev = &small_antes[a];
    D_003FA910 = &D_00498840[a];

    D_004BECC0.count = 64;
    t.base = D_003FAA68;
    D_004BECC0.tag = 0x6DC18000;
    m = D_004BECC0.m;
    for (b = 0; b < 64; b++) {
        for (j = 0; j < 3; j++) {
            for (k = 0; k < 3; k++) {
                if (j == k) {
                    *at(m[b], j, k) = 4096;
                }
            }
        }
    }
    for (n = -64; n < 64; n++) {
        D_004BFB78[n + 64] = lib_powf(1.05946314f, (f32)n);
    }
}
