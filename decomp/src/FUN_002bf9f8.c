#include "../include/function_names.h"
struct E { short delta; short index; void (*fn)(void *, int); };
struct Obj { int a; int b; struct E *vt; };
struct Node { int a, b, c; struct Obj *obj; };
struct It { int a; struct Node *cur; int c[6]; };
#ifdef __mips__
extern void FUN_00174ce0(struct It *, void *, int);
#else
extern void FUN_00174ce0(struct It *, void *, long long);
#endif
extern void FUN_00174dc8(struct It *);
extern void FUN_00174d78(struct It *, int);

void StandardEffects_v12(char *self)
{
    struct It it;
    struct Node *n;

    FUN_00174ce0(&it, self + 4, 0);
    for (n = it.cur; n; n = it.cur) {
        struct Obj *o = n->obj;
        if (o)
            o->vt[21].fn((char *)o + o->vt[21].delta, 3);
        FUN_00174dc8(&it);
    }
    FUN_00174d78(&it, 2);
}
