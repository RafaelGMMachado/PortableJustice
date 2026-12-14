#include "../include/common.h"
struct VEnt { short delta; short index; void *(*fn)(); };
struct VEntF { short delta; short index; float (*fn)(); };
typedef struct V3 { int x; int y; int z; } V3;
typedef struct O {
    void *vt;
    short s4;
    char p6[0x7A];
    float x80;
    float x84;
    char p88[0x20];
    char sub[0x2FC];
    int f3A4;
} O;
extern int D_003F736C;
extern s64 FUN_00188fc8(void *o);
extern int FUN_001072f8(void *a, V3 *b, float c, void *d, int e);
extern float FUN_00142c98(int a);
extern float FUN_00142d50(int a);

int FUN_001c8be8(O *o, float k) {
    void **t0;
    void **t1;
    void **t2;
    void **t3;
    void *v0;
    void *v1;
    void *v2;
    void *v3;
    void *v4;
    V3 loc;
    int r;
    float s;
    float c;
    float x;
    float y;

    o->f3A4 = D_003F736C;
    if ((s32)(FUN_00188fc8(o) & 1)) {
        v0 = *(void **)o;
        t0 = ((struct VEnt *)v0)[42].fn((char *)o + ((struct VEnt *)v0)[42].delta);
        v1 = *(void **)t0;
        r = FUN_001072f8(o->sub, 0, k * ((struct VEntF *)v1)[13].fn((char *)t0 + ((struct VEnt *)v1)[13].delta), &o->x80, 0);
    } else {
        v0 = *(void **)o;
        t1 = ((struct VEnt *)v0)[1].fn((char *)o + ((struct VEnt *)v0)[1].delta);
        v2 = *(void **)o;
        loc = *(V3 *)t1;
        t2 = ((struct VEnt *)v2)[42].fn((char *)o + ((struct VEnt *)v2)[42].delta);
        v3 = *(void **)t2;
        r = FUN_001072f8(o->sub, &loc, k * ((struct VEntF *)v3)[13].fn((char *)t2 + ((struct VEnt *)v3)[13].delta), &o->x80, 0);
    }
    s = FUN_00142c98(o->s4 - 0x4000);
    c = FUN_00142d50(o->s4 - 0x4000);
    x = -o->x80;
    y = o->x84;
    o->x80 = x * s + y * c;
    o->x84 = x * c - y * s;
    return r;
}
