#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Self {
    char pad0[0xFC];
    s16 idA;         /* 0xFC */
    V3 pos;          /* 0x100 */
    s32 f10C;
    f32 f110;
    void *target;    /* 0x114 */
    char pad118[4];
    s32 f11C;
    s32 f120;
    char pad124[4];
    s32 f128;
    f32 step;        /* 0x12C */
    s32 f130;
    char pad134[4];
    s16 kind;        /* 0x138 */
    char pad13A[4];
    s16 f13E;
    char pad140[2];
    s16 idB;         /* 0x142 */
    s16 f144;
} Self;

extern V3 D_006BC8F0;

extern void FUN_00109bb8(Self *);
extern s16 FUN_0010a5e8(Self *);
extern s16 FUN_0010a5f0(Self *);
extern void FUN_00109ca8(Self *, s32, s32);

void FUN_0010e138(Self *self, void *target, s32 a2, s32 a3, s32 kind, f32 a4, f32 time)
{
    if (target != 0) {
        FUN_00109bb8(self);
        self->kind = kind;
        self->target = target;
        self->pos = D_006BC8F0;
        self->f110 = a4;
        self->f10C = a2;
        self->idA = FUN_0010a5e8(self);
        self->f128 = 0;
        self->step = 1.0f / (f32)(s32)(time * 60.0f);
        self->idB = FUN_0010a5f0(self);
        self->f13E = a3;
        self->f130 = 0;
        self->f144 = 0;
        self->f11C = 0;
        self->f120 = 0;
        FUN_00109ca8(self, 6, 0);
    }
}
