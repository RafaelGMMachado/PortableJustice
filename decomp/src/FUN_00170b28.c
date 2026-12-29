typedef short s16;

typedef struct VE { s16 delta; s16 index; int (*fn)(void *); } VE;
typedef struct Obj { char pad0[0x64C]; VE *vt; } Obj;
typedef struct Node { int key; Obj *obj; int f8; } Node;
typedef struct List { int a; unsigned int n; char pad8[0x20 - 8]; Obj *cur; } List;

extern Node *FUN_00386628(List *, int);

void FUN_00170b28(List *l)
{
    Obj *old = l->cur;
    int i;
    unsigned int k;

    l->cur = 0;
    for (i = l->n - 1; i >= 0; i--) {
        Obj *o = FUN_00386628(l, i)->obj;
        if (o->vt[16].fn((char *)o + o->vt[16].delta) != 0) {
            l->cur = FUN_00386628(l, i)->obj;
            break;
        }
    }
    if ((old != 0 && l->cur == 0) || (old == 0 && l->cur != 0)) {
        for (k = 0; k < l->n; k++) {
            FUN_00386628(l, k)->f8 = 1;
        }
    }
}
