#include "../include/function_names.h"
struct VEnt { short delta; short index; void *(*fn)(); };

extern char D_003F9C88[];
extern char D_003E91F0[];
extern char D_003E9200[];
extern int D_003F736C;
extern void *lump_get_entry(void *, void *, int);
extern int FUN_00106938(void *, void *, int, float, float);
extern int FUN_001085f8(void *);

void FUN_002fb848(void ***arg0)
{
    void **s0;
    void **v1;
    void **r1;
    void **r2;
    void **r3;
    char *a1 = 0;

    switch (((int *)arg0)[2]) {
    case 0: a1 = D_003E91F0; break;
    case 1: a1 = D_003E9200; break;
    }
    s0 = lump_get_entry(D_003F9C88, a1, 1);
    v1 = *arg0;
    r1 = ((struct VEnt *)*v1)[36].fn((char *)v1 + ((struct VEnt *)*v1)[36].delta);
    r2 = ((struct VEnt *)*r1)[8].fn((char *)r1 + ((struct VEnt *)*r1)[8].delta);
    r3 = ((struct VEnt *)*r2)[11].fn((char *)r2 + ((struct VEnt *)*r2)[11].delta);
    FUN_00106938(r3, s0, 0x800, 0.1f, 0.1f);
    ((int *)arg0)[3] = FUN_001085f8(s0) + D_003F736C;
}
