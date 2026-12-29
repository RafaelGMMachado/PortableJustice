#include "../include/function_names.h"
typedef int s32;
typedef float f32;

struct O {
    s32 f0;
    void *f4;
    s32 f8;
    f32 fC;
    char *f10;
};

extern char D_003BF768[];
void *FUN_00294700(void);
void *FUN_00294738(void *, s32);

struct O *ProjectileEffect_construct(struct O *self, s32 a1, s32 a2)
{
    self->f8 = 0;
    self->fC = 1.0f;
    self->f0 = a1;
    self->f10 = D_003BF768;
    self->f4 = FUN_00294738(FUN_00294700(), a2);
    return self;
}
