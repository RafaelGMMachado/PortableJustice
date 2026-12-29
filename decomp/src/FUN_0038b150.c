/* Libera e loga (elemento de 16 bytes). Nomes são hipóteses. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

struct Obj {
    u8 pad0[8];
    s32 width;    /* 0x08 */
    u8 padC[0x1C];
    s32 handle;   /* 0x28 */
    s32 height;   /* 0x2C */
};

extern void debug_print(s32, const char *, ...);
extern void FUN_0017d000(s32);
extern const char D_003D4830[];

void FUN_0038b150(struct Obj *self) {
    if (self->handle) {
        FUN_0017d000(self->handle);
    }
    debug_print(2, D_003D4830, self, self->width, self->height, 16, self->width * 16, self->height * 16);
}
