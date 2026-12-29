#include "../include/function_names.h"
typedef short s16; typedef int s32; typedef float f32;

typedef struct { s16 d; s16 pad; void *f; } VE;
typedef struct { char *vt; } Obj;
typedef struct { f32 x, y, z; } V3;
typedef struct { s32 w[12]; } Info;

extern void *lib_memset(void *, s32, s32);
extern void FUN_0017e048(void *, V3 *, void *, void *, f32, s32, Info *);

#define ENT(o, off) ((VE *)(((Obj *)(o))->vt + (off)))
#define VCALL(T, o, off) ({ char *o_ = (char *)(o); VE *e_ = ENT(o_, off); ((T (*)(void *))e_->f)(o_ + e_->d); })

Info FUN_00189318(Obj *self, s32 arg2)
{
    Info info;
    void *a;
    V3 pos;
    void *b;
    void *c;

    lib_memset(&info, 0, sizeof(info));
    a = VCALL(void *, VCALL(void *, self, 0x138), 0x10);
    pos = *VCALL(V3 *, self, 0x8);
    b = VCALL(void *, self, 0x18);
    c = VCALL(void *, VCALL(void *, VCALL(void *, self, 0x120), 0x40), 0x58);
    FUN_0017e048(a, &pos, b, c, VCALL(f32, self, 0x78), arg2, &info);
    return info;
}
