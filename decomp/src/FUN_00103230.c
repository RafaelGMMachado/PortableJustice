/* Comando de script: desenha um efeito no alvo escolhido, com os parâmetros dados. */
#include "../include/function_names.h"
#include "../include/common.h"

extern char *D_003A4D00[];
extern void FUN_0018b530(char *who, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, f32 x, f32 y, f32 z,
                         s32 h, s32 i, s32 j, s32 k, s32 l);

s32 script_setParticle(void *ctx, s32 *args)
{
    FUN_0018b530(D_003A4D00[args[1]], args[2], args[3], args[4], args[5], args[6], args[7], args[8],
                 args[10], args[11], args[12], args[9], args[13], args[14], args[15], 0);
    return 0;
}
