#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct VEnt {
    s16 d;
    s16 pad;
    void *(*f)(void *);
} VEnt;

typedef struct Base {
    VEnt *vt;
} Base;

typedef struct Entry {
    void *key;  /* 0x00 */
    void *obj;  /* 0x04 */
    s8 layer;   /* 0x08 */
} Entry;

extern Entry D_005EAE70[];
extern u8 D_005EAD70[];
extern u8 D_003FAF70;
extern char D_003D1BB8[];
extern s32 D_003F7370;
extern void debug_print(s32, void *, ...);

static inline void *vcall(Base *o, s32 n)
{
    return o->vt[n].f((u8 *)o + o->vt[n].d);
}

void FUN_001819d0(Base *obj, s32 layer)
{
    void *key;
    char pad[16];

    if (D_003FAF70 >= 250) {
        debug_print(2, D_003D1BB8, D_003F7370);
        return;
    }
    key = vcall((Base *)vcall(obj, 39), 2);
    D_005EAE70[D_003FAF70].obj = obj;
    D_005EAE70[D_003FAF70].key = key;
    D_005EAE70[D_003FAF70].layer = layer;
    D_005EAD70[D_003FAF70] = D_003FAF70;
    D_003FAF70++;
}
