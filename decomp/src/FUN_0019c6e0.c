#include "../include/function_names.h"
extern void IScript_construct(void *);
extern void lib_memset(void *, int, int);
extern void lib_strncpy(void *, char *, int);
extern char D_003B70B8[];

char *ScriptFile_construct(char *self, char *name)
{
    IScript_construct(self);
    *(char **)self = D_003B70B8;
    *(int *)(self + 4) = 0;
    *(int *)(self + 0x100) = 0;
    *(int *)(self + 0xD8) = 1;
    lib_memset(self + 8, 0, 0x8C);
    if (name) {
        lib_strncpy(self + 0x94, name, 0x40);
        self[0xD4] = 0;
    } else {
        self[0x94] = 0;
    }
    return self;
}
