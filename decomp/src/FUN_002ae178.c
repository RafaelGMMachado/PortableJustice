#include "../include/function_names.h"
extern char D_003C1328[];
void FUN_00173278(void *);
void FUN_001730e0(void *, int);
void GameObject_destroy(void *, int);
void FUN_0017b3b0(void *);

void Meteor_destroy(char *self, int flags) {
    char *m = self + 0x64;
    *(char **)self = D_003C1328;
    FUN_00173278(m);
    FUN_001730e0(m, 2);
    GameObject_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
