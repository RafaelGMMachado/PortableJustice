#include "../include/function_names.h"
#include "../include/common.h"

#define MISALIGNED(p) (((__SIZE_TYPE__)(p)) & 3)

extern s32 D_003FABF8;
extern s8 D_00681958[];
extern char D_003F7F20[];
extern char D_003F7F28[];
extern char D_00575A18[];
extern s32 D_003F75C8;

extern void FUN_00147c78(s32);
extern void sound_clear_game(void);
extern void FUN_0019d2b0(void);
extern s32 FUN_00171bc0(s8 *);
extern s32 FUN_0010a780(s32, s8 *);
extern s32 FUN_001cd318(s8 *);
extern s32 FUN_001ad4c0(s8 *);
extern s32 lib_sprintf(char *, char *, ...);
extern char *lib_strcat(char *, char *);
extern char *lib_strcpy(char *, char *);

void FUN_0019ba58(void)
{
    char buf[32];
    s8 *p;
    s32 slot;

    p = D_00681958;
    FUN_00147c78(8);
    sound_clear_game();
    FUN_0019d2b0();
    
    p++; slot = p[-1];
    while (MISALIGNED(p)) p++;
    p += FUN_00171bc0(p);
    while (MISALIGNED(p)) p++;
    p += FUN_0010a780(D_003FABF8, p);
    while (MISALIGNED(p)) p++;
    p += FUN_001cd318(p);
    while (MISALIGNED(p)) p++;
    FUN_001ad4c0(p);
    lib_sprintf(buf, D_003F7F20, slot);
    if (slot == 1)
        lib_strcat(buf, D_003F7F28);
    lib_strcpy(D_00575A18, buf);
    D_003F75C8 = 1;
}
