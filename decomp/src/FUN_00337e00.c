#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { s32 id; char pad4[0xB4]; } Hero;

extern s32 D_003FA174;
extern s32 D_003FABF8;
extern Hero D_006C2D60[];
extern char D_004C0120[];
extern const char D_003EE618[], D_003EE628[], D_003EE638[], D_003EE648[], D_003EE658[];
extern const char D_003EE668[], D_003EE678[], D_003EE690[], D_003EE6A8[];

extern s32 lib_strcmp(const char *a, const char *b);
extern void FUN_00110da8(void *cheats);
extern void FUN_00109ca8(s32 a, s32 b, s32 c);
extern void FUN_00110f38(void *cheats, s32 count);
extern void FUN_00111260(void *cheats, s32 count);
extern void FUN_00110c88(void *cheats, s32 on);
extern void FUN_00110c68(void *cheats, s32 on);
extern void FUN_00110d30(void *cheats, s32 on);
extern signed char player_pad_index(s32 player);
extern void FUN_001ad0d0(s32 id, s32 value);
extern void FUN_001abe00(s32 id, s32 value);
extern void FUN_001c77d8(Hero *hero);
extern void FUN_001abb80(Hero *hero);

void flash_command_cheat(void *self, const char *cmd, const char *arg, s32 value)
{
    if (lib_strcmp(cmd, D_003EE618) == 0) {
        FUN_00110da8(D_004C0120);
    } else if (lib_strcmp(cmd, D_003EE628) == 0) {
        if (value)
            FUN_00109ca8(D_003FABF8, 7, 0);
        else
            FUN_00109ca8(D_003FABF8, 1, 0);
    } else if (lib_strcmp(cmd, D_003EE638) == 0) {
        FUN_00110f38(D_004C0120, 0x20);
    } else if (lib_strcmp(cmd, D_003EE648) == 0) {
        FUN_00111260(D_004C0120, 0xFA);
    } else if (lib_strcmp(cmd, D_003EE658) == 0) {
        FUN_00110c88(D_004C0120, value);
    } else if (lib_strcmp(cmd, D_003EE668) == 0) {
        FUN_00110c68(D_004C0120, value);
    } else if (lib_strcmp(cmd, D_003EE678) == 0) {
        FUN_00110d30(D_004C0120, value);
    } else if (lib_strcmp(cmd, D_003EE690) == 0) {
        Hero *hero = &D_006C2D60[player_pad_index(D_003FA174)];

        FUN_001ad0d0(hero->id, value);
        FUN_001c77d8(hero);
        FUN_001abb80(hero);
    } else if (lib_strcmp(cmd, D_003EE6A8) == 0) {
        Hero *hero = &D_006C2D60[player_pad_index(D_003FA174)];

        FUN_001abe00(hero->id, value);
        FUN_001abb80(hero);
    }
}
