struct E { short delta; short index; void (*fn)(void *, int); };
struct Obj { int a; int b; struct E *vt; };
struct Node { int a, b, c; struct Obj *obj; };
struct It { int a; struct Node *cur; int c[6]; };
extern void FUN_00174ce0(struct It *, void *, int);
extern void FUN_00174dc8(struct It *);
extern void FUN_00174d78(struct It *, int);

void FUN_002bff18(char *self, int arg)
{
    struct It it;
    struct Node *n;

    FUN_00174ce0(&it, self + 4, 0);
    for (n = it.cur; n; n = it.cur) {
        struct Obj *o = n->obj;
        o->vt[5].fn((char *)o + o->vt[5].delta, arg);
        FUN_00174dc8(&it);
    }
    FUN_00174d78(&it, 2);
}
