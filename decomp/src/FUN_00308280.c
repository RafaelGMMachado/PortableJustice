#include "../include/function_names.h"
struct VEnt { short delta; short index; void *(*fn)(); };

extern char D_003E9FF0[];
extern char D_003EA000[];
extern char D_003EA010[];
extern void *lump_get_entry(void *, void *, int);
extern void FUN_00106a88(float, void *, void *, int);

void GuardianDeathState_v1(void ***arg0)
{
    void *s0 = 0;
    void **v1;
    void **r1;
    void **r2;
    void **r3;

    switch (((int *)*arg0)[0x87]) {
    case 0:
    case 1:
        s0 = lump_get_entry(D_003E9FF0, D_003EA000, 1);
        break;
    case 2:
        s0 = lump_get_entry(D_003E9FF0, D_003EA010, 1);
        break;
    }
    v1 = *arg0;
    r1 = ((struct VEnt *)*v1)[36].fn((char *)v1 + ((struct VEnt *)*v1)[36].delta);
    r2 = ((struct VEnt *)*r1)[8].fn((char *)r1 + ((struct VEnt *)*r1)[8].delta);
    r3 = ((struct VEnt *)*r2)[11].fn((char *)r2 + ((struct VEnt *)*r2)[11].delta);
    FUN_00106a88(0.1f, r3, s0, 0x806);
}
