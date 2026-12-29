#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
struct VT;
struct Obj { struct VT *vt; };
struct VE { s16 d; s16 i; struct Obj *(*f)(void *); };
struct VE2 { s16 d; s16 i; s32 (*f)(void *, void *); };
struct VT { char pad[0x20]; struct VE2 e20; char pad2[0x150 - 0x28]; struct VE e150; };
void *EffectCharmed_type(void);
s32 FUN_0021c210(struct Obj *arg0) {
    struct VE *e = &arg0->vt->e150;
    struct Obj *o = e->f((char *)arg0 + e->d);
    struct VE2 *e2 = &o->vt->e20;
    char *t = (char *)o + e2->d;
    s32 r = e2->f(t, EffectCharmed_type());
    return r != 0;
}
