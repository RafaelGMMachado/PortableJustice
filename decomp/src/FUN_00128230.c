#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct { u8 a[8]; s32 b; } V3__FUN_00128230;
struct Obj__FUN_00128230 {
    char pad0[8];
    char *vt;
    s32 fc;
    s32 f10;
    V3__FUN_00128230 a;
    V3__FUN_00128230 b;
    s32 f2c;
    s32 f30;
    s32 f34;
};
extern char D_003B4AD8[];
void Effect_construct(void *, void *);

struct Obj__FUN_00128230 *EffectVelocity_construct(struct Obj__FUN_00128230 *self, void *owner, s32 kind,
                                       V3__FUN_00128230 *pos, s32 p5, s32 p6, s32 p7)
{
    Effect_construct(self, owner);
    self->fc = kind;
    self->f10 = 0;
    self->vt = D_003B4AD8;
    self->a = *pos;
    self->b = *pos;
    self->f2c = p5;
    self->f30 = p6;
    self->f34 = p7;
    return self;
}
