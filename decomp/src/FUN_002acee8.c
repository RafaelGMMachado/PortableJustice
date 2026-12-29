#include "../include/function_names.h"
typedef float f32;
typedef int s32;
typedef struct V3 { f32 x, y, z; } V3;
typedef struct Self {
    char p0[0x11C];
    s32 f11C;
    s32 f120;
    char p124[4];
    f32 f128;
    s32 f12C;
    char p130[0x10];
    s32 f140;
} Self;

extern void FUN_002acab8(Self *self);
extern void FUN_00186828(Self *self, V3 *v, s32 a, s32 b, s32 c, s32 d);
extern void Breakable_v23(Self *self);

void BreakableBarrel_v23(Self *self)
{
    if (++self->f140 >= 0xB4) {
        FUN_002acab8(self);
    }
    if (self->f120 != 0) {
        if (self->f11C != 0) {
            V3 v;

            self->f128 -= 100.0f;
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = self->f128;
            FUN_00186828(self, &v, 0, 0, 0, 0);
            if (self->f128 == 0.0f) {
                self->f11C = 0;
            }
        } else {
            self->f120 = 0;
            self->f128 = 3000.0f;
        }
    }
    self->f12C += 0x5DC;
    if (self->f12C > 0xFFFD) {
        self->f12C = 0;
    }
    Breakable_v23(self);
}
