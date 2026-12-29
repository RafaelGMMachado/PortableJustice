#include "../include/function_names.h"
#include "../include/common.h"

extern char *lib_strchr(char *, s32);
extern s32 lib_atoi(const char *);
extern s32 lib_strncmp(const char *, const char *, u32);
extern void flash_command_get(void *, char *, char *, s32);
extern void flash_command_set(void *, char *, char *, s32);
extern void flash_command_cheat(void *, char *, char *, s32);
extern void flash_command_text(void *, char *, char *, s32);
extern void flash_command_menu(void *, char *, char *, s32);
extern void flash_command_menu3(void *, char *, char *, s32);
extern void flash_command_menu2(void *, char *, char *, s32);
extern void flash_command_game(void *, char *, char *, s32);
extern const char D_003FA2E8[];
extern const char D_003FA2F0[];
extern const char D_003FA2F8[];
extern const char D_003FA300[];

void flash_command(void *self, char *cmd) {
    char *arg = 0;
    char *comma = lib_strchr(cmd, ',');
    s32 value = 0;

    if (comma != 0) {
        *comma = 0;
        arg = comma + 1;
        while (*arg == ' ') {
            arg++;
        }
        value = lib_atoi(arg);
    }
    if (lib_strncmp(cmd, D_003FA2E8, 3) == 0) {
        flash_command_get(self, cmd + 4, arg, value);
    } else if (lib_strncmp(cmd, D_003FA2F0, 3) == 0) {
        flash_command_set(self, cmd + 4, arg, value);
    } else if (lib_strncmp(cmd, D_003FA2F8, 5) == 0) {
        flash_command_cheat(self, cmd + 6, arg, value);
    } else if (lib_strncmp(cmd, D_003FA300, 7) == 0) {
        flash_command_text(self, cmd + 8, arg, value);
    } else if (*cmd < 'H') {
        flash_command_menu(self, cmd, arg, value);
    } else if (*cmd < 'O') {
        flash_command_menu3(self, cmd, arg, value);
    } else if (*cmd < 'V') {
        flash_command_menu2(self, cmd, arg, value);
    } else {
        flash_command_game(self, cmd, arg, value);
    }
    if (comma != 0) {
        *comma = ',';
    }
}
