#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, void *);
extern void effect_on_fire_add(void *, s32, s32);

struct Inner { s32 pad[2]; f32 r; };
struct Self { s32 pad; struct Inner *in; };

void RobotFlamethrowerParticleEffect_v6(struct Self *self, void *b, void *a, f32 *outAmt, s32 *outX) {
    f32 r = self->in->r;
    FUN_00163408(r, r, a, b, 0x30, 0, outAmt, outX, 0);
    effect_on_fire_add(a, 0xB4, 0);
}
