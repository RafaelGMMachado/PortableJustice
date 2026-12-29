#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;
typedef int s64 __attribute__((mode(DI)));
extern s32 D_003F9E6C;
asm(".extern D_003F9E6C, 4");
typedef struct Self { u8 pad[0x48C]; s32 f48c; } Self;
s64 actor_get_flags(Self *);
void FUN_00188fd0(Self *, s64);

void FUN_003186a8(Self *self) {
    if (++D_003F9E6C == 10) {
        FUN_00188fd0(self, actor_get_flags(self) & ~0x200000);
        self->f48c = 0;
        D_003F9E6C = 0;
    }
}
