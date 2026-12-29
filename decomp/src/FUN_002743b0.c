#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

struct O {
    void *vt;
    char p4[0x54];
    void *vt58;
    char p5c[0x4C];
    char f_a8[0x10];
    char p_b8[0xFC];
    char f1b4[4];
    char f1b8[0x4C];
    char f204[0x1C];
    char f220[0x48];
    char f268[0x30];
    char f298[0xA8];
    char f340[0xC];
    char f34c[4];
};

extern char D_003BD3A8[];
extern char D_003BD430[];
extern void FUN_001578b8(void *, s32);
extern void list_free_all(void *);
extern void FUN_0017b3b0(void *);
extern void GameObject_destroy(void *, s32);
extern void CreatureBehavior_destroy(void *, s32);
extern void StandardExternalForce_destroy(void *, s32);
extern void StandardModel_destroy(void *, s32);
extern void StandardEffects_destroy(void *, s32);
extern void FUN_00394da8(void *, s32);

void Creature_destroy(struct O *self, s32 flags) {
    self->vt58 = D_003BD3A8;
    self->vt = D_003BD430;
    StandardExternalForce_destroy(self->f34c, 2);
    StandardEffects_destroy(self->f340, 2);
    CreatureBehavior_destroy(self->f298, 2);
    StandardModel_destroy(self->f268, 2);
    FUN_001578b8(self->f220, 2);
    list_free_all(self->f204);
    list_free_all(self->f1b8);
    list_free_all(self->f1b4);
    FUN_00394da8(self->f_a8, 2);
    GameObject_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
