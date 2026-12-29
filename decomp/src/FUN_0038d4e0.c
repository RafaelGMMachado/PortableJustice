#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
struct Tri { s32 a, b, c; };
static inline void tri_clear(struct Tri *p) { p->a = 0; p->b = 0; p->c = 0; }
struct O__FUN_0038d2a8 {char p[12]; char *vt; s32 pad; s32 f14; struct Tri t; s32 pad2[2]; struct Tri u; };
struct O__FUN_0038d2a8 *PlayerState_construct_0038d2a8(struct O__FUN_0038d2a8 *a0);
extern s8 D_003B7F38[];

struct O__FUN_0038d2a8 *PlayerStateLiftObject_construct_0038d4e0(struct O__FUN_0038d2a8 *arg0) {
    PlayerState_construct_0038d2a8(arg0);
    arg0->f14 = 0;
    arg0->vt = (char *)D_003B7F38;
    tri_clear(&arg0->t);
    tri_clear(&arg0->u);
    return arg0;
}
