#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

struct VEnt { s16 delta; s16 index; void *(*fn)(void *); };

struct Obj__FUN_00267c48 {
    char *vt;
    char pad4[0x234];
    s32 f238;
    u8 f23c;
};

extern char D_003BC3F8[];
void IBehavior_construct_003941d8(struct Obj__FUN_00267c48 *);
void StandardAction_construct(void *, void *);
void StandardAnimation_construct(void *);
void StandardBehaviorThread_construct(void *);
void *StandardActivityMetrics_construct(void *, void *);

struct Obj__FUN_00267c48 *ImmobileBehavior_construct(struct Obj__FUN_00267c48 *o, char *s)
{
    char *p = (char *)o + 0x3C;

    IBehavior_construct_003941d8(o);
    o->vt = D_003BC3F8;
    StandardAction_construct((char *)o + 4, p);
    StandardAnimation_construct(p);
    StandardBehaviorThread_construct((char *)o + 0x158);
    StandardBehaviorThread_construct((char *)o + 0x1B8);
    StandardActivityMetrics_construct((char *)o + 0x218, ((struct VEnt *)*(char **)s + 1)->fn(s + ((struct VEnt *)*(char **)s + 1)->delta));
    o->f23c = 1;
    o->f238 = 0;
    return o;
}
