#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
typedef int s64 __attribute__((mode(DI)));

typedef struct VT { char p0[0x40]; s16 adj; s16 pad; s32 (*fn)(void *); } VT;
typedef struct Sub { VT *vt; } Sub;
typedef struct Obj { char *p0; char p4[0x14]; Sub *sub; } Obj;

void PlayerStateAttack_v2(char *);
s64 actor_get_flags(s32);
void FUN_001e1318(Sub *, s32);

void PlayerBotStateAttack_v2(Obj *arg0) {
    Sub *s;
    PlayerStateAttack_v2(arg0->p0 + 0x4E8);
    s = arg0->sub;
    if (s->vt->fn((char *)s + s->vt->adj) != 0) {
        s = arg0->sub;
        if (actor_get_flags(s->vt->fn((char *)s + s->vt->adj)) & ((s64)0x8000 << 18)) {
            FUN_001e1318(arg0->sub, 0);
        }
    }
}
