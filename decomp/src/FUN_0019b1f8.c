/* Define o tipo dos dois personagens e monta os blocos seguintes no buffer, cada um
   alinhado em 4 bytes. */
#include "../include/common.h"

#define MISALIGNED(p) (((__SIZE_TYPE__)(p)) & 3)

typedef struct { s32 kind; char pad[0xB4]; } Entry;

extern Entry D_006C2D60[];
extern char D_00667AF8[];
extern s32 FUN_00171bc0(char *);
extern void FUN_001ad4c0(char *);

void FUN_0019b1f8(void)
{
    char *p;

    D_006C2D60[0].kind = 0;
    D_006C2D60[1].kind = 2;
    p = D_00667AF8;
    while (MISALIGNED(p)) p++;
    p += FUN_00171bc0(p);
    while (MISALIGNED(p)) p++;
    FUN_001ad4c0(p);
}
