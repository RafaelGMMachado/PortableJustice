#include "../include/function_names.h"
struct Obj { int a, b, c; char *vt; int h; unsigned char b14; int w18; };
extern char D_003B7E18[];
extern void PlayerState_construct_00388370(struct Obj *, struct Obj *);
extern void *handle_target(int *);
extern void handle_set(int *, void *);

struct Obj *PlayerStateJumpAutoHit_construct_00387d08(struct Obj *arg0, struct Obj *arg1)
{
    PlayerState_construct_00388370(arg0, arg1);
    arg0->h = 0;
    arg0->vt = D_003B7E18;
    handle_set(&arg0->h, handle_target(&arg1->h));
    arg0->b14 = arg1->b14;
    arg0->w18 = arg1->w18;
    return arg0;
}
