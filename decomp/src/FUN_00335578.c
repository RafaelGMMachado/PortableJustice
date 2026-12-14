#include "../include/common.h"

extern char *FUN_00374dd4(char *, s32);
extern s32 FUN_00376cc0(const char *);
extern s32 FUN_003754d8(const char *, const char *, u32);
extern void FUN_00335898(void *, char *, char *, s32);
extern void FUN_00337a30(void *, char *, char *, s32);
extern void FUN_00337e00(void *, char *, char *, s32);
extern void FUN_00338008(void *, char *, char *, s32);
extern void FUN_00338800(void *, char *, char *, s32);
extern void FUN_00339b40(void *, char *, char *, s32);
extern void FUN_00339ff0(void *, char *, char *, s32);
extern void FUN_0033af58(void *, char *, char *, s32);
extern const char D_003FA2E8[];
extern const char D_003FA2F0[];
extern const char D_003FA2F8[];
extern const char D_003FA300[];

void FUN_00335578(void *self, char *cmd) {
    char *arg = 0;
    char *comma = FUN_00374dd4(cmd, ',');
    s32 value = 0;

    if (comma != 0) {
        *comma = 0;
        arg = comma + 1;
        while (*arg == ' ') {
            arg++;
        }
        value = FUN_00376cc0(arg);
    }
    if (FUN_003754d8(cmd, D_003FA2E8, 3) == 0) {
        FUN_00335898(self, cmd + 4, arg, value);
    } else if (FUN_003754d8(cmd, D_003FA2F0, 3) == 0) {
        FUN_00337a30(self, cmd + 4, arg, value);
    } else if (FUN_003754d8(cmd, D_003FA2F8, 5) == 0) {
        FUN_00337e00(self, cmd + 6, arg, value);
    } else if (FUN_003754d8(cmd, D_003FA300, 7) == 0) {
        FUN_00338008(self, cmd + 8, arg, value);
    } else if (*cmd < 'H') {
        FUN_00338800(self, cmd, arg, value);
    } else if (*cmd < 'O') {
        FUN_00339b40(self, cmd, arg, value);
    } else if (*cmd < 'V') {
        FUN_00339ff0(self, cmd, arg, value);
    } else {
        FUN_0033af58(self, cmd, arg, value);
    }
    if (comma != 0) {
        *comma = ',';
    }
}
