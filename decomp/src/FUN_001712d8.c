#include "../include/function_names.h"
typedef struct V { short d; short i; void *(*f)(); } V;
typedef struct Obj { char pad[0x64C]; V *vt; } Obj;
typedef struct Node { int a; Obj *obj; } Node;
typedef struct List { int a; unsigned n; } List;
extern Node *FUN_00386628(List *, unsigned);
extern int lib_strcasecmp(void *, char *);

Obj *FUN_001712d8(List *l, char *key)
{
    unsigned i;
    for (i = 0; i < l->n; i++) {
        Obj *o = FUN_00386628(l, i)->obj;
        if (lib_strcasecmp(o->vt[2].f((char *)o + o->vt[2].d), key) == 0) {
            return FUN_00386628(l, i)->obj;
        }
    }
    return 0;
}
