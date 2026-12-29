#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
typedef int s64 __attribute__((mode(DI)));

typedef struct VEnt {
    s16 d;
    s16 pad;
    void *(*f)(void *);
} VEnt;

typedef struct Actor {
    VEnt *vt;
} Actor;

typedef struct VEntU {
    s16 d;
    s16 pad;
    u32 (*f)(void *);
} VEntU;

typedef struct Model {
    VEntU *vt;
} Model;

typedef struct VEntV {
    s16 d;
    s16 pad;
    void (*f)(void *);
} VEntV;

typedef struct Entry {
    Actor *obj;  /* 0x00 */
    s32 layer;   /* 0x04 */
} Entry;

extern Entry D_005EAB70[];
extern s32 D_003F7DA0;
extern s8 D_003F7D24;
extern s64 actor_get_flags(void *);
asm(".extern D_003F7DA0, 4");

static inline void *vcall(Actor *o, s32 n)
{
    return o->vt[n].f((u8 *)o + o->vt[n].d);
}

static inline u32 vcall_u(Model *o, s32 n)
{
    return o->vt[n].f((u8 *)o + o->vt[n].d);
}

static inline void vcall_v(Actor *o, s32 n)
{
    VEntV *e = (VEntV *)&o->vt[n];

    e->f((u8 *)o + e->d);
}

void FUN_001817f8(Actor *obj, s32 layer)
{
    s32 i;
    s32 found;

    if (!(actor_get_flags(obj) & 0x20000000) && (vcall_u((Model *)vcall(obj, 39), 10) >> 24) == 0) {
        D_003F7D24 = layer;
        vcall_v(obj, 24);
    } else if (D_003F7DA0 != 0x40) {
        if (!(actor_get_flags(obj) & 0x100000)) {
            D_005EAB70[D_003F7DA0].obj = obj;
            D_005EAB70[D_003F7DA0].layer = layer;
            D_003F7DA0++;
        } else {
            found = 0;
            for (i = 0; i < D_003F7DA0; i++) {
                if (!(actor_get_flags(D_005EAB70[i].obj) & 0x100000)) {
                    D_005EAB70[D_003F7DA0].obj = D_005EAB70[i].obj;
                    D_005EAB70[D_003F7DA0].layer = D_005EAB70[i].layer;
                    D_005EAB70[i].obj = obj;
                    D_005EAB70[i].layer = layer;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                D_005EAB70[D_003F7DA0].obj = obj;
                D_005EAB70[D_003F7DA0].layer = layer;
            }
            D_003F7DA0++;
        }
    }
}
