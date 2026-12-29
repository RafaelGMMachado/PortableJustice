/* FUN_001abcf0: razão entre +0x08 e +0x0C da entrada i de D_003A5CE0 (0x78 bytes cada).
 * A tabela é membro de um objeto (struct): como array solto o cc1 não deixa a cópia do ponteiro.
 * São 13 entradas (laço da FUN_0010f098). */
#include "../include/ee_float.h"
typedef int s32;
typedef float f32;

typedef struct {
    char p0[8];
    f32 x8; /* 0x08 */
    f32 xC; /* 0x0C */
    char p10[0x68];
} Ent;

extern struct { Ent e[13]; } D_003A5CE0;

f32 FUN_001abcf0(s32 i)
{
    return EE_DIV(D_003A5CE0.e[i].x8, D_003A5CE0.e[i].xC);
}
