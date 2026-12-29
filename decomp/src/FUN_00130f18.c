#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEntry {
    s16 d;
    s16 pad;
    void *f;
} VEntry;

typedef struct Obj {
    VEntry *vt;
} Obj;

typedef struct A {
    char pad0[4];
    void *h4;
    char pad8[4];
    s32 fC;
} A;

typedef struct B {
    char pad0[4];
    void *h4;
    f32 f8;
    char padC[4];
    s32 f10;
    char pad14[0xC];
    s32 f20;
} B;

typedef void *(*GetFn)(void *);

extern s64 actor_get_flags(void *);
extern void *handle_target(void *);
extern f32 FUN_00187d78(void *, void *);

void EffectZatannaBlock_v3(A *a0, B *a1)
{
    Obj *o;
    void *h;
    VEntry *e;

    if (a0->fC & 1) {
        o = handle_target(&a1->h4);
        if (!(a1->f10 & 0x20)) {
            if (o != 0) {
                h = handle_target(&a0->h4);
                e = (VEntry *)((char *)o->vt + 8);
                if (-0.1f < FUN_00187d78(h, ((GetFn)e->f)((char *)o + e->d))) {
                    if (a1->f10 & 0x8000) {
                        a1->f8 = a1->f8 * 0.5f;
                    } else {
                        a1->f8 = 0.0f;
                    }
                    if (actor_get_flags(o) & 0x40000000) {
                        a1->f20 = 1;
                    }
                    a0->fC = (a0->fC & ~0xE) | 0xA;
                }
            }
        }
    }
}
