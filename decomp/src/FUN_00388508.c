#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct Elt8 { s32 a, b; } Elt8;
typedef struct Blk12 { s32 a, b, c; } Blk12;

typedef struct Obj {
    void *vt;
    s32 f4;
    Elt8 a[16];
    u8 c;
    u8 d;
    char pad[2];
    Blk12 e;
} Obj;

extern char D_003C3788[];
extern Obj *ISteering_construct_00388740(Obj *a0, Obj *src); /* construtor de cópia da base; ignora src */

Obj *StandardSteering_construct_00388508(Obj *self, Obj *src) {
    Elt8 *d;
    Elt8 *s;
    s32 i;

    ISteering_construct_00388740(self, src);
    d = self->a;
    i = 15;
    self->vt = D_003C3788;
    s = src->a;
    self->f4 = src->f4;
    do {
        i -= 1;
        *d = *s;
        d++;
        s++;
    } while (i != -1);
    self->c = src->c;
    self->d = src->d;
    self->e = src->e;
    return self;
}
