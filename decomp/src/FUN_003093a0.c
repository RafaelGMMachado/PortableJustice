/* FUN_003093a0: toca o efeito na parte do personagem e guarda o instante de fim. Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef short s16; typedef int s32; typedef float f32;

struct VEnt { s16 delta; s16 index; void *(*fn)(); };
struct Self { void **owner; s32 f4; s32 f8; s32 fC; };

extern char D_003EA220[];
extern s32 D_003F736C;
extern void *lump_get_entry(char *, s32, s32);
extern s32 FUN_00106938(void *, void *, s32, f32, f32);
extern s32 FUN_001085f8(void *);

void GuardianTransitionState_v1(struct Self *self)
{
    void *res;
    void **v1;
    void **r1;
    void **r2;
    void **r3;

    res = lump_get_entry(D_003EA220, self->f8, 1);
    v1 = self->owner;
    r1 = ((struct VEnt *)*v1)[36].fn((char *)v1 + ((struct VEnt *)*v1)[36].delta);
    r2 = ((struct VEnt *)*r1)[8].fn((char *)r1 + ((struct VEnt *)*r1)[8].delta);
    r3 = ((struct VEnt *)*r2)[11].fn((char *)r2 + ((struct VEnt *)*r2)[11].delta);
    FUN_00106938(r3, res, 0x802, 0.15f, 0.1f);
    self->fC = D_003F736C + FUN_001085f8(res) - 15;
}
