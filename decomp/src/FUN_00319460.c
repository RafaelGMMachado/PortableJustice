#include "../include/function_names.h"
typedef int s32;

extern s32 D_003FBF0C, D_003FBF10, D_003FBF14, D_003FBF18;
extern s32 FUN_003612e8(s32);
extern s32 sceSifAllocIopHeap(s32);
extern void FUN_00358d30(void *(*alloc)(s32, s32), void (*release)(void *));
extern void *func_00319CA0(s32, s32);
extern void FUN_00319d00(void *);

/* Prepara a leitura de audio/filme e registra as funcoes de alocar e liberar (nomes sao hipoteses). */
void movie_init(void)
{
    D_003FBF18 = 0;
    D_003FBF0C = 0;
    D_003FBF14 = 0;
    D_003FBF10 = sceSifAllocIopHeap(FUN_003612e8(2));
    FUN_00358d30(func_00319CA0, FUN_00319d00);
}
