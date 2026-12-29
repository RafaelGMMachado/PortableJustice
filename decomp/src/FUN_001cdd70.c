#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

struct VT1 { char p[0x118]; s16 adj; s16 pad; struct O2 *(*fn)(void *); };
struct O1 { struct VT1 *vt; char p[0x3D8]; s32 f3dc; };
struct VT2 { char p[0x50]; s16 adj; s16 pad; void (*fn)(void *, f32); };
struct O2 { struct VT2 *vt; };
typedef struct Obj { struct O1 *o; char p[0x58]; s32 f5c; } Obj;
typedef struct G { s32 a; s32 b; s32 c; f32 d; } G;

extern G D_006C2ED0;
extern s32 D_003F7278;
void FUN_001cd560(struct O1 *);
s32 FUN_0031c6a0(void);

void PlayerStateAttack_v1(Obj *arg0) {
    struct O1 *o;
    struct O2 *b;

    if (arg0->o->f3dc != 0) {
        FUN_001cd560(arg0->o);
        o = arg0->o;
        b = o->vt->fn((char *)o + o->vt->adj);
        b->vt->fn((char *)b + b->vt->adj, 0.0f);
    }
    arg0->f5c = 0;
    D_006C2ED0.d = 1.25f;
    D_006C2ED0.a = 0;
    D_003F7278 = FUN_0031c6a0();
}
