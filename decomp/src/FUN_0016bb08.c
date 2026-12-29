#include "../include/function_names.h"
typedef short s16;

typedef struct VE { s16 delta; s16 index; void *(*fn)(void *); } VE;
typedef struct Obj {
    char pad0[0x510];
    int f510;
    int f514;
    float f518;
    int f51C;
    char pad520[0x64C - 0x520];
    VE *vt;
} Obj;

extern void *D_003F7AE0;
extern void FUN_0016ba48(Obj *, float);
extern void FUN_00170958(void *, void *);

void HUDMessage_v12(Obj *self)
{
    float old = self->f518;

    if (self->f51C != 0 && old != (float)self->f514) {
        if (self->f510 == 0)
            FUN_0016ba48(self, (float)self->f514);
        else
            FUN_0016ba48(self, old + (float)self->f514 / (float)self->f510);
        if ((float)self->f514 < self->f518)
            FUN_0016ba48(self, (float)self->f514);
    } else {
    asm(""); /* sem instrução: impede o cc1 de apagar o teste de f51C, que o original repete */
    if (self->f51C == 0 && old != 0.0f) {
        if (self->f510 == 0)
            FUN_0016ba48(self, 0.0f);
        else
            FUN_0016ba48(self, old - (float)self->f514 / (float)self->f510);
        if (self->f518 <= 0.0f)
            FUN_0016ba48(self, 0.0f);
    }
    }
    if ((old == 0.0f || self->f518 == 0.0f) && old != self->f518) {
        void *list = D_003F7AE0;
        FUN_00170958(list, self->vt[2].fn((char *)self + self->vt[2].delta));
    }
}
