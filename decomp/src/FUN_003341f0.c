#include "../include/common.h"

typedef struct Obj3341f0 {
    char pad0[0xB8];
    char unkB8[4];
} Obj3341f0;

extern char *FUN_0033f840(void *, char *);
extern u32 FUN_003751d8(const char *);
extern s32 FUN_003754d8(const char *, const char *, u32);
extern s32 FUN_00335578(Obj3341f0 *, char *);
extern char D_003FA2B0[];

void FUN_003341f0(Obj3341f0 *self) {
    char buf[128];
    char *s = FUN_0033f840(self->unkB8, buf);

    if (s != 0 && FUN_003751d8(s) >= 4 && FUN_003754d8(s, D_003FA2B0, 3) == 0) {
        FUN_00335578(self, s + 4);
    }
}
