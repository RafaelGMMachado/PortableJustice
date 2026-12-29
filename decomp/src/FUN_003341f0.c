#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Obj3341f0 {
    char pad0[0xB8];
    char unkB8[4];
} Obj3341f0;

extern char *FUN_0033f840(void *, char *);
extern u32 lib_strlen(const char *);
extern s32 lib_strncmp(const char *, const char *, u32);
extern s32 flash_command(Obj3341f0 *, char *);
extern char D_003FA2B0[];

void FUN_003341f0(Obj3341f0 *self) {
    char buf[128];
    char *s = FUN_0033f840(self->unkB8, buf);

    if (s != 0 && lib_strlen(s) >= 4 && lib_strncmp(s, D_003FA2B0, 3) == 0) {
        flash_command(self, s + 4);
    }
}
