#include "../include/function_names.h"
typedef short s16;

typedef struct VE { s16 delta; s16 index; int (*fn)(); } VE;
typedef struct Obj { char pad0[0x64C]; VE *vt; } Obj;
typedef struct Node { int key; Obj *obj; int dirty; } Node;
typedef struct List { int a; unsigned int n; char pad8[0x14 - 8]; int next; } List;

extern Node *FUN_00386628(List *, unsigned int);
extern int lib_strcasecmp(const void *, const void *);
extern void FUN_00170c10(List *, int);
extern void FUN_003866f0(List *, Node *);
extern void debug_print(int, const char *, ...);
extern void FUN_00170958(List *, const void *);
extern void FUN_00170b28(List *);
extern char D_003CFDA0[];

#define VCALL(o, k) ((o)->vt[k].fn((char *)(o) + (o)->vt[k].delta))

static inline const char *name(Obj *o)
{
    return (const char *)(__SIZE_TYPE__)VCALL(o, 2);
}

int FUN_00170650(List *l, Obj *o)
{
    if (VCALL(o, 16) == 0) {
        int ids[32];
        int count = 0;
        unsigned int i;

        if (VCALL(o, 3) == 0) {
            for (i = 0; i < l->n; i++) {
                Obj *p = FUN_00386628(l, i)->obj;
                if (lib_strcasecmp(name(p), name(o)) == 0) {
                    Obj *q = FUN_00386628(l, i)->obj;
                    if (VCALL(q, 16) == 0)
                        ids[count++] = FUN_00386628(l, i)->key;
                }
            }
        } else {
            VE *e = &o->vt[4];
            if (e->fn((char *)o + e->delta, VCALL(o, 6)) == 0) {
                unsigned int j;
                for (j = 0; j < l->n; j++) {
                    Obj *p = FUN_00386628(l, j)->obj;
                    if (VCALL(p, 16) == 0 && name(p) == name(o) && VCALL(p, 6) == VCALL(o, 6))
                        ids[count++] = FUN_00386628(l, j)->key;
                }
            }
        }
        while (count != 0)
            FUN_00170c10(l, ids[--count]);
    }
    {
        Node node;
        node.key = l->next;
        node.obj = o;
        node.dirty = 0;
        FUN_003866f0(l, &node);
        ((void (*)(void *, int))o->vt[8].fn)((char *)o + o->vt[8].delta, l->next++);
        debug_print(0x800000, D_003CFDA0, l->n);
        FUN_00170958(l, name(o));
        FUN_00170b28(l);
        return node.key;
    }
}
