#include "../include/function_names.h"
typedef short s16;
typedef int s32;

typedef struct VE { s16 delta; s16 index; void *(*fn)(void *, ...); } VE;
typedef struct Obj { char pad[0x64C]; VE *vt; } Obj;
typedef struct Node { s32 key; Obj *obj; } Node;
typedef struct List { s32 a; unsigned n; } List;

extern Node *FUN_00386628(List *, unsigned);
extern void FUN_00386768(List *, unsigned);
extern void FUN_00170958(List *, void *);
extern void FUN_00170b28(List *);
extern void debug_print(s32, char *, ...);
extern char D_003CFDF0[];

s32 FUN_00170c10(List *l, s32 key)
{
    s32 found = 0;
    unsigned i;
    void *last = 0;

    for (i = 0; i < l->n; i++) {
        if (FUN_00386628(l, i)->key == key) {
            Obj *o = FUN_00386628(l, i)->obj;
            last = o->vt[2].fn((char *)o + o->vt[2].delta);
            o = FUN_00386628(l, i)->obj;
            if (o != 0) {
                o->vt[1].fn((char *)o + o->vt[1].delta, 3);
            }
            FUN_00386768(l, i);
            found = 1;
            debug_print(0x800000, D_003CFDF0, l->n);
        }
    }
    if (found == 1) {
        FUN_00170958(l, last);
    }
    FUN_00170b28(l);
    return found;
}
