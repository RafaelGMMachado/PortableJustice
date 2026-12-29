#include "../include/function_names.h"
struct Vec { float x, y, z; };
struct V2 { short delta; short idx; void *fn; };
struct O { struct V2 *vt; };
extern int D_003F75AC;
extern void *FUN_0017b380(int);
extern int EffectBurstIceChunks_construct(void *, struct O *, int);
extern void FUN_00296e58(struct Vec *, float);

int FUN_0011ba58(struct O *o, int a)
{
    struct Vec v;
    struct Vec *r;
    float f;
    int res;
    if (!D_003F75AC) {
        res = EffectBurstIceChunks_construct(FUN_0017b380(0xC), o, a) != 0;
    } else {
        r = ((struct Vec *(*)(void *))o->vt[1].fn)((char *)o + o->vt[1].delta);
        v = *r;
        f = ((float (*)(void *))o->vt[7].fn)((char *)o + o->vt[7].delta);
        v.z += f * 0.5f;
        FUN_00296e58(&v, 1.5f);
        res = 0;
    }
    return res;
}
