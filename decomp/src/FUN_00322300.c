/* Copies the 12-byte vector *v to a local and forwards it with the short arg (sign-extended) to FUN_00322348. */
#include "../include/target_mask.h"
struct V { int a; int b; int c; };
extern void FUN_00322348(struct V *, float, short, float, float, TargetMask, void *, void *, int, int, int);

void FUN_00322300(struct V *v, short s, TargetMask a2, void *a3, void *a4, int a5, float r, float fov, float dist)
{
    struct V t = *v;

    FUN_00322348(&t, r, s, fov, dist, a2, a3, a4, 1, a5, 0);
}
