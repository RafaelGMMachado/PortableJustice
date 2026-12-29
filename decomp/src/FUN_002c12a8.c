#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct VE { s16 delta; s16 index; void *fn; } VE;
typedef struct Obj { VE *vt; } Obj;

typedef struct Ev {
    s32 f0;
    void *h;          /* +4 */
    f32 force;        /* +8 */
} Ev;

extern s32 StandardSlave_v10(void *);
extern void FUN_002c2228(void *);
extern void *handle_target(void *);
extern f32 FUN_00165b78(void *);
extern void FUN_002c1760(void *, s32, void *, f32);
extern void FUN_00182110(void *);

#define VC(T, o, n) ({ Obj *_o = (Obj *)(o); ((T (*)(void *))(*(VE **)_o)[n].fn)((char *)_o + (*(VE **)_o)[n].delta); })

void Swingable_v30(Obj *self, Ev *ev)
{
    f32 force;

    if (StandardSlave_v10((char *)self + 0x88)) {
        return;
    }
    FUN_002c2228(self);
    force = ev->force;
    force *= FUN_00165b78(handle_target(&ev->h));
    {
        Obj *o = VC(Obj *, self, 41);
        VE *e = &o->vt[10];
        char *t = (char *)o + e->delta;
        f32 v = VC(f32, VC(Obj *, self, 41), 11);

        ((void (*)(void *, f32))e->fn)(t, v - force);
    }
    if (VC(f32, VC(Obj *, self, 41), 11) < 0.0f) {
        FUN_002c1760(self, 0, handle_target(&ev->h), force);
        FUN_00182110(self);
    }
}
