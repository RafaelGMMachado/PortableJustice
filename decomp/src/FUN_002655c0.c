#include "../include/function_names.h"
extern char D_003BBFA8[];
void FUN_00173278(void *);
void FUN_001730e0(void *, int);
void Effect_destroy(void *, int);
void FUN_0017b3b0(void *);

void EffectLightHalo_destroy(char *self, int flags) {
    char *m = self + 0x18;
    *(char **)(self + 8) = D_003BBFA8;
    FUN_00173278(m);
    FUN_001730e0(m, 2);
    Effect_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
