#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct B { char pad[0xAE]; u16 flags; } B;
typedef struct A { s32 pad; B *b; } A;
s32 CreatureAnimation_v6(A *arg0) {
    s32 f = arg0->b->flags;
    if (!(f & 8)) f = 8;
    else if (!(f & 0x10)) f = 0x10;
    else if (!(f & 0x20)) f = 0x20;
    else { f = (f & 0x8000) ? 0 : 0x8000; }
    return f;
}
