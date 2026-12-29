#include "../include/function_names.h"
struct VEnt { short delta; short index; void *(*fn)(void *); };
struct VEntF { short delta; short index; void *(*fn)(void *, float); };
struct Obj { void *vt; char pad[0x3DC - 4]; int f3dc; };
struct Big { struct VEnt *vt; char pad[0x78C - 4]; int state; };
extern float D_003F737C;
extern void FUN_001cd7e0(struct Big *);

void PlayerStateFlyStop_v2(struct Big **arg0)
{
    struct Big *o = *arg0;
    if (o->state == 10) {
        void **t = o->vt[35].fn((char *)o + o->vt[35].delta);
        struct VEntF *vt = *(struct VEntF **)t;
        vt[10].fn((char *)t + vt[10].delta, -D_003F737C / 60.0f);
        *(int *)((char *)*arg0 + 0x3DC) = 0;
        FUN_001cd7e0(*arg0);
    }
}
