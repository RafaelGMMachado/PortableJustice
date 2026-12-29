#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct VE { s16 delta; s16 index; void *fn; } VE;
typedef struct State { char p0[4]; VE *vt; } State;

struct Self {
    char *vt;
    char p4[0x54];
    s8 cur;           /* 0x58 */
    State **states;   /* 0x5C */
    char p60[0x40];
    char *vtA0;       /* 0xA0 */
    char mA4[0x470 - 0xA4];
    char h470[4];
    char h474[4];
};

extern char D_003C5918[];
extern char D_003C5AC0[];

extern void list_free_all(void *);
extern void StandardEffects_destroy(void *, s32);
extern void StandardModel_destroy(void *, s32);
extern void StandardExternalForce_destroy(void *, s32);
extern void SimpleBehavior_destroy(void *, s32);
extern void FUN_001a5b18(void *, s32);
extern void GuardianAttackState_HomingAttack_v1(void *, s32);
extern void GuardianAttackState_LauncherAttack_v1(void *, s32);
extern void GuardianAttackState_GatlinAttack_v1(void *, s32);
extern void GuardianAttackState_MeleeAttack_v1(void *, s32);
extern void GameObject_destroy(void *, s32);
extern void FUN_0017b3b0(void *);

void boss_Guardian_destroy(struct Self *self, s32 flags)
{
    char *p = (char *)self;

    self->vt = D_003C5918;
    {
        State *s = self->states[self->cur];
        VE *e = &s->vt[2];
        ((void (*)(void *))e->fn)((char *)s + e->delta);
    }
    list_free_all(p + 0x474);
    list_free_all(p + 0x470);
    StandardEffects_destroy(p + 0x440, 2);
    StandardModel_destroy(p + 0x410, 2);
    StandardExternalForce_destroy(p + 0x3F4, 2);
    SimpleBehavior_destroy(p + 0x238, 2);
    FUN_001a5b18(p + 0x1D8, 2);
    self->vtA0 = D_003C5AC0;
    GuardianAttackState_HomingAttack_v1(p + 0x194, 2);
    GuardianAttackState_LauncherAttack_v1(p + 0x180, 2);
    GuardianAttackState_GatlinAttack_v1(p + 0x16C, 2);
    GuardianAttackState_MeleeAttack_v1(p + 0x144, 2);
    GuardianAttackState_MeleeAttack_v1(p + 0x11C, 2);
    GuardianAttackState_MeleeAttack_v1(p + 0xF4, 2);
    GuardianAttackState_MeleeAttack_v1(p + 0xCC, 2);
    GuardianAttackState_MeleeAttack_v1(p + 0xA4, 2);
    GameObject_destroy(self, 0);
    if (flags & 1) {
        FUN_0017b3b0(self);
    }
}
