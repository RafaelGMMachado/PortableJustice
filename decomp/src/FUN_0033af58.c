#include "../include/function_names.h"
#include "../include/common.h"

extern char D_003EF098[];
extern char D_003EF0B0[];
extern char D_003EF0C8[];
extern char D_003EF0D8[];
extern char D_003FA360[];
extern char D_003FA7C8[];
extern s32 D_003F7DF8;
extern s32 D_003FA174;
extern s32 D_003FA20C;

extern s32 lib_strcmp(const char *, const char *);
extern void FUN_00189fa8(s32, f32);
extern void flash_set_variable(void *, void *, void *, s32);
extern void debug_print(s32, const char *, ...);
extern void FUN_003303e8(const char *);

void flash_command_game(void *self, const char *cmd, s32 unused, const char *arg) {
    if (lib_strcmp(cmd, D_003EF098) == 0) {
        s32 old = D_003F7DF8;

        D_003F7DF8 = 1;
        FUN_00189fa8(D_003FA174, 0.3f);
        D_003F7DF8 = old;
    } else if (lib_strcmp(cmd, D_003EF0B0) == 0) {
        D_003FA20C = 1;
    } else if (lib_strcmp(cmd, D_003EF0C8) == 0) {
        flash_set_variable(self, D_003FA7C8, D_003FA360, 0);
        debug_print(0x40000, D_003EF0D8, arg);
        FUN_003303e8(arg);
    }
}
