#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

struct E { char pad0[0x20]; f32 f20; };

extern s32 D_003FABF0;
extern s32 D_003F8058;
extern s32 D_003F8038[2];
extern u16 D_003F8060[2];
extern s32 D_003F8064;
asm(".extern D_003FABF0, 4");
asm(".extern D_003F8058, 4");
asm(".extern D_003F8038, 8");
asm(".extern D_003F8060, 4");
asm(".extern D_003F8064, 4");

extern struct E *pad_input(s32 a0);
extern signed char player_pad_index(s32 a0);

static inline f32 my_fabsf(f32 x) {
#ifdef __mips__
    asm("abs.s %0,%0" : "+f"(x));
#else
    x = __builtin_fabsf(x);
#endif
    return x;
}

void FUN_001a6770(void) {
    f32 v;

    if (D_003F8058 != 0 && D_003F8038[D_003F8064] != 0) {
        v = pad_input(D_003FABF0 != 1 ? player_pad_index(D_003F8064) : 0)->f20;
        if (my_fabsf(v) > 0.04f)
            D_003F8060[D_003F8064] += (s32)(v * 600.0f);
    }
}
