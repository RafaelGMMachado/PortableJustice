#include "../include/function_names.h"
typedef unsigned int u64 __attribute__((mode(DI)));
typedef struct O {
    char *vt;
    short s4;
    char p6[2];
    float f8;
    float fC;
    char c10;
    char c11;
    char p12[6];
    int i18;
    int i1C;
    int i20;
    int i24;
    int i28;
    char *p2C;
    int i30;
    int i34;
    int i38;
    int i3C;
    int i40;
    short s44;
    unsigned char c46;
    char c47;
    char c48;
    char p49[7];
    u64 q50;
} O;
extern char D_003B6EB0[];
extern char D_003F7DE8[];
extern void IBody_construct_00388848(O *);

O *GameObject_construct_00188710(O *o)
{
    int *sub;
    IBody_construct_00388848(o);
    o->vt = D_003B6EB0;
    sub = &o->i38;
    o->c10 = 0x19;
    o->f8 = 24.0f;
    o->fC = 72.0f;
    o->c11 = 0x49;
    o->p2C = D_003F7DE8;
    o->s4 = 0;
    o->i18 = 0;
    o->i1C = 0;
    o->i20 = 0;
    o->i24 = 0;
    o->i28 = 0;
    o->i30 = 0;
    o->i34 = 0;
    o->i38 = 0;
    sub[1] = 0;
    sub[2] = 0;
    o->s44 = 1;
    o->c46 = 0xFC;
    o->q50 = (u64)0x8000 << 18;
    o->c47 = 0;
    o->c48 = 0;
    return o;
}
