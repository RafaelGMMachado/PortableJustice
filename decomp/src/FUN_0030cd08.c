#include "../include/function_names.h"
typedef struct VEnt { short delta; short index; void (*fn)(void *, int); } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Name { char c[10]; } Name;
typedef struct Self {
    char p0[0x94];
    int f94;
    char p98[4];
    int f9C;
    char pA0[4];
    unsigned char fA4;
    char pA5[3];
    int fA8;
    int fAC;
} Self;

extern char D_003EA6A8[];
extern char D_003EA798[];
extern const Name D_003EA788;
extern void FUN_001a5a88(char *, char *, void *, float);
extern void FUN_0030c458(int);
extern void FUN_00184030(char *name, Obj **out, int max);

void boss_WMLeaderFusionGeneratorTrigger_v34(Self *self, int a1)
{
    if (a1 == 1 && self->f9C == 0 && self->fA8 <= 0 && self->fAC == 0) {
        Name name;
        Obj *found[2];

        FUN_001a5a88(D_003EA6A8, D_003EA798, self, 1.0f);
        self->f9C = a1;
        FUN_0030c458(self->f94);
        name = D_003EA788;
        name.c[8] = self->fA4 + '0';
        FUN_00184030(name.c, found, 2);
        found[0]->vt[34].fn((char *)found[0] + found[0]->vt[34].delta, -1);
    }
}
