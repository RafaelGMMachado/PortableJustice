#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;
typedef struct Sub { s32 f0; s32 f4; } Sub;
typedef struct Self { u8 pad[0x30]; Sub sub; } Self;
void *FUN_00253da0(void *);
void FUN_0019d108(Sub *, void *);
s32 FUN_0019d150(Sub *);

s32 StandardScripting_v11(Self *self, void *arg) {
    Sub *s = &self->sub;
    if (s->f4 == 0x7FFFFFFF)
        return 0;
    FUN_0019d108(s, FUN_00253da0(arg));
    return FUN_0019d150(s) != 0;
}
