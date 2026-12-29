#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
extern float sqrtf(float);
extern s32 D_003F736C;
extern void FUN_001c8be8(void *, f32);
struct VT { char p[0x28]; s16 adj; s16 pad; s32 (*fn)(void *, s32); };
struct Item { char p[0xC]; struct VT *vt; };
typedef struct { char pad[0x3DC]; s32 x3DC; char pad1[0x72C - 0x3E0]; struct Item *items[22]; s32 cur; char pad2[4]; s32 x78C; } Inner;
typedef struct { Inner *p; s32 x4; s32 x8; s32 pad0; f32 x10; s32 x14; } Obj;
typedef struct { char pad[0x18]; f32 x; f32 y; } In;

void PlayerStateLanding_v3(Obj *o, In *in) {
    f32 len = sqrtf(in->x * in->x + in->y * in->y);

    if (!(0.1f < len) && D_003F736C < o->x8) {
        FUN_001c8be8(o->p, o->x10);
        o->x14 = 0;
    } else {
        Inner *p;
        struct Item *it;
        struct VT *t;
        o->p->x3DC = 0;
        o->x14 = 0;
        p = o->p;
        it = p->items[p->cur];
        t = it->vt;
        if (t->fn((char *)it + t->adj, 0))
            p->x78C = 0;
    }
}
