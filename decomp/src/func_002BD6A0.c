#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct Obj {
    u8 pad0[0x58];
    u16 flags;     /* 0x58 */
} Obj;

void StandardBehaviorThread_v7(Obj *self, u16 f) {
    if ((f & 1) && ((self->flags ^ 1) & 1)) {
        f &= 0xFFF8;
        f |= 1;
    } else if ((f & 2) && !(self->flags & 2)) {
        f &= 0xFFF8;
        f |= 2;
    } else if ((f & 4) && !(self->flags & 4)) {
        f &= 0xFFF8;
        f |= 4;
    }
    if (f & 7)
        self->flags &= 0xFFF8;
    if ((f & 0x10) && !(self->flags & 0x10)) {
        f &= 0xFFCF;
        f |= 0x10;
    } else if ((f & 0x20) && !(self->flags & 0x20)) {
        f &= 0xFFCF;
        f |= 0x20;
    }
    if (f & 0x30)
        self->flags &= 0xFFCF;
    self->flags |= f;
}
