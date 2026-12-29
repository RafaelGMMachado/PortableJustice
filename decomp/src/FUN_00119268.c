#include "../include/function_names.h"
asm(".extern D_003F7178, 4");
asm(".extern D_003F717C, 4");
asm(".extern D_003F7180, 4");
asm(".extern D_003F7184, 4");
asm(".extern D_003F7188, 4");
typedef int s32; typedef float f32;

extern char *D_003A5390[];
extern char D_003A5460[];
extern char D_003A5470[];
extern char D_003CA568[];
extern char D_003F7170[];
extern s32 D_003F7178;
extern s32 D_003F717C;
extern char *D_003F7180;
extern s32 D_003F7184;
extern s32 D_003F7188;
extern char D_003F7190[];
extern char D_003F7198[];
extern s32 D_003F7E04;
extern s32 D_003FA9AC;
extern f32 D_003FA9B0;
extern char D_003FA9B8[8];
extern char D_00575A21[];

extern void FUN_001197e0(s32);
extern void sound_clear_game(void);
extern void FUN_0018a0a8(void);
extern void debug_print(s32, char *, ...);
extern s32 lib_strcmp(char *, char *);
extern void lib_strcpy(char *, char *);
extern void lib_memset(void *, s32, s32);

void FUN_00119268(char *name, char *arg1, char *text, s32 flags)
{
    s32 i;

    D_003F717C = 1;
    D_003F7178 = 1;
    D_003FA9B0 = 1.0f;
    D_003F7184 = 0;
    D_003F7188 = 0;
    for (i = 0; i < 48; i++) {
        if (lib_strcmp(D_003A5390[i], name) != 0) continue;
        FUN_001197e0(i);
        break;
    }
    debug_print(2, D_003CA568, name);
    sound_clear_game();
    D_003FA9AC = flags | 0x8F0;
    FUN_0018a0a8();
    if (lib_strcmp(D_00575A21, D_003F7190) == 0) {
        D_003FA9AC = D_003F7E04 | 0x8F0;
    }
    if (lib_strcmp(D_00575A21, D_003F7198) == 0 && lib_strcmp(name, D_003F7170) == 0) {
        D_003FA9AC = 0;
    }
    D_003F7180 = arg1;
    if (text != 0) {
        lib_strcpy(D_003A5460, text);
    } else {
        D_003A5460[0] = 0;
    }
    lib_strcpy(D_003A5470, name);
    lib_memset(D_003FA9B8, 0, 8);
}
