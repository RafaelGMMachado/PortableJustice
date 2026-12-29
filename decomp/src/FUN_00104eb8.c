#include "../include/function_names.h"
struct B { char p0[0x1c]; short s1c; char p1[2]; float f20; float f24; char p2[4]; float f2c; float f30; };
struct A { char p0[4]; struct B *b; char p1[0x10]; float t; unsigned short flags; };
extern void anim_update_pose(struct A *);

void FUN_00104eb8(struct A *a)
{
    if (a->flags & 0x800) {
        struct B *b;
        float t;
        anim_update_pose(a);
        b = a->b;
        t = a->t - (float)b->s1c;
        b->f20 = b->f20 - (b->f20 + b->f2c * t);
        b->f24 = b->f24 - (b->f24 + b->f30 * t);
    }
}
