#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;

typedef struct S {
    s32 x, y, z;
} S;

typedef struct O {
    char p[12];
    char *vt;
    s32 pad[3];
    s32 a, b;
    S sub;
} O;

O *PlayerState_construct_0038d2a8(O *a0);

extern s8 D_003B7E90;

O *PlayerStateKnockBack_construct_0038d3a0(O *arg0) {
    S *t;

    PlayerState_construct_0038d2a8(arg0);

    arg0->a = 0;
    arg0->b = 0;
    arg0->vt = &D_003B7E90;

    t = &arg0->sub;

    t->x = 0;
    t->y = 0;
    t->z = 0;

    return arg0;
}
