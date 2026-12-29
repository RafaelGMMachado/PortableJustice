#include "../include/common.h"

#define MISALIGNED(p) (((__SIZE_TYPE__)(p)) & 3)

extern s32 D_003FABF8;
extern char D_00681958[];

extern s32 FUN_00171b08(char *);
extern s32 FUN_0010a658(s32, char *);
extern s32 FUN_001cd258(char *);
extern void FUN_001ad3a8(char *);

void FUN_0019b950(s8 arg0) {
    char *p;

    p = D_00681958;
    *p++ = arg0;
    while (MISALIGNED(p)) p++;
    p += FUN_00171b08(p);
    while (MISALIGNED(p)) p++;
    p += FUN_0010a658(D_003FABF8, p);
    while (MISALIGNED(p)) p++;
    p += FUN_001cd258(p);
    while (MISALIGNED(p)) p++;
    FUN_001ad3a8(p);
}
