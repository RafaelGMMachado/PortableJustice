#include "../include/function_names.h"
typedef struct V { short d; short i; void *(*f)(); } V;
typedef struct Obj { char pad[0x64C]; V *vt; } Obj;
typedef struct Node { int a; Obj *obj; } Node;
typedef struct List { int a; unsigned n; } List;
extern Node *FUN_00386628(List *, unsigned);
extern int lib_strcasecmp(void *, char *);

static inline void *kind(Obj *o) { return o->vt[6].f((char *)o + o->vt[6].d); }
static inline void *name(Obj *o) { return o->vt[2].f((char *)o + o->vt[2].d); }

Obj *FUN_00171408(List *l, char *key, void *type)
{
    unsigned i;
    for (i = 0; i < l->n; i++) {
        if (kind(FUN_00386628(l, i)->obj) == type && lib_strcasecmp(name(FUN_00386628(l, i)->obj), key) == 0) {
            return FUN_00386628(l, i)->obj;
        }
    }
    return 0;
}
