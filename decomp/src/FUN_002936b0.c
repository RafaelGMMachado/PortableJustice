#include "../include/function_names.h"
#include "../include/common.h"

struct Sub { char pad[0xC]; float f; };
struct Obj { int w0; struct Sub *sub; unsigned int flags; int w0c; void *vt; int idx; int f18; };
extern void ProjectileEffect_construct(struct Obj *, void *, int);
extern u64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, u64);
extern char D_003BED28[];

struct Obj *MaceThrowEffect_construct(struct Obj *arg0, void *arg1, int arg2)
{
    ProjectileEffect_construct(arg0, arg1, arg2);
    arg0->vt = D_003BED28;
    arg0->flags |= 0x14;
    arg0->idx = -1;
    arg0->f18 = 0;
    arg0->sub->f = 50.0f;
    FUN_00188fd0(arg1, actor_get_flags(arg1) | ((u64)0x8000 << 20));
    return arg0;
}
