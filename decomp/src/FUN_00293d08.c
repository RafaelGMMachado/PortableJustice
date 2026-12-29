#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
struct VE { s16 d; s16 i; f32 (*f)(void *); };
struct VE2 { s16 d; s16 i; void (*f)(void *, f32); };
struct VT { struct VE e[15]; struct VE e15; struct VE2 e16; };
struct Obj { struct VT *vt; };

void GuardianHomingEffect_v2(struct Obj **arg0) {
    struct Obj *o = *arg0;
    struct VE *e3 = &o->vt->e15;
    struct VE2 *e4 = &o->vt->e16;
    char *p4 = (char *)o + e4->d;
    f32 r = e3->f((char *)o + e3->d);
    e4->f(p4, r * 0.5f);
}
