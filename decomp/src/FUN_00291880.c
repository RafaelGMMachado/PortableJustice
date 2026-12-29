#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, void *);

struct Inner { s32 pad[2]; f32 r; };
struct Self { s32 pad; struct Inner *in; u32 flags; };

s32 WaterboltEffect_v6(struct Self *self, void *b, void *a, f32 *outAmt, s32 *outX) {
    u32 fl = 0x08000080;
    f32 r = self->in->r;
    if (self->flags & 0x100)
        fl |= 0x800;
    return FUN_00163408(r, r, a, b, fl, 0, outAmt, outX, 0);
}
