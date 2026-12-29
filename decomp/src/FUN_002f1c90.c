#include "../include/function_names.h"
extern char D_003E8990[];
extern char D_003E8790[];
extern char *D_003F9BB4;
asm(".extern D_003F9BB4, 4");
extern void FUN_002cae10(char *, char *);
extern int lump_get_entry(char *, char *, int);
extern int FUN_001a43f8(int, char *, float);
extern void FUN_001a36b8(int);
static __inline__ int *pmax(int *a, int *b) { return *a < *b ? b : a; }

void FUN_002f1c90(char *self, int v)
{
    FUN_002cae10(self, D_003E8990);
    *(int *)(self + 0x48C) = 5;
    *(int *)(self + 0x490) = 0;
    {
        int lo = 300;
        *(int *)(self + 0x510) = *pmax(&lo, &v);
    }
    if (*(int *)(self + 0x578) == -1) {
        int r = FUN_001a43f8(lump_get_entry(D_003E8790, D_003F9BB4, 1), self, 1.0f);
        *(int *)(self + 0x578) = r;
        FUN_001a36b8(r);
    }
}
