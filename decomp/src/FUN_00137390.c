/* g++ 2.95 constructor shape (hypothesis). */
#include "../include/function_names.h"
typedef unsigned char u8;
typedef int s32;
typedef unsigned int u32;
typedef float f32;

struct Target {
    char pad0[0x3E8];
    s32 f3E8;
};
struct Flags {
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
};
union F14 {
    u8 byte;
    struct Flags w;
};
struct Self {
    s32 f0;
    s32 handle;
    void *vtbl;
    s32 fC;
    f32 f10;
    union F14 f14;
};

extern char D_003B2DE8[];
extern void Effect_construct(struct Self *, char *);
extern struct Target *handle_target(void *);

struct Self *EffectFootShuffle_construct(struct Self *self, char *actor, s32 a, s32 b, f32 x)
{
    Effect_construct(self, actor);
    self->vtbl = D_003B2DE8;
    self->fC = a;
    self->f10 = x;
    self->f14.byte = (self->f14.byte | 1) & 0xF9;
    handle_target(&self->handle)->f3E8 = 1;
    self->f14.w.b2 = (b != 0);
    return self;
}
