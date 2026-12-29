#include "../include/function_names.h"
typedef short s16;

typedef struct VE { s16 delta; s16 index; void *(*fn)(void *); } VE;
typedef struct Obj {
    char pad0[0x518];
    float f518;
    int f51C;
    char pad520[0x64C - 0x520];
    VE *vt;
} Obj;
typedef struct Node { int key; Obj *obj; } Node;
typedef struct List { int a; unsigned int n; } List;

extern int D_003F736C;
extern char D_003CFDC8[];
extern char D_003CF2D0[];
extern void debug_print(int, const char *, ...);
extern int lib_strcasecmp(const void *, const void *);
extern Node *FUN_00386628(List *, unsigned int);
extern void FUN_0016b868(Obj *, int);

static inline int kind(Obj *o)
{
    return (int)(__SIZE_TYPE__)o->vt[6].fn((char *)o + o->vt[6].delta);
}

int FUN_00170958(List *l, void *name)
{
    int count[7];
    int i;
    unsigned int k;
    int next = 0;
    int isDefault;

    debug_print(0x800000, D_003CFDC8, D_003F736C);
    for (i = 6; i >= 0; i--)
        count[i] = 0;
    isDefault = lib_strcasecmp(name, D_003CF2D0) == 0;
    k = 0;
    while (k < l->n) {
        if (!(FUN_00386628(l, k)->obj->f518 < 0.03f) || FUN_00386628(l, k)->obj->f51C != 0) {
            Obj *o = FUN_00386628(l, k)->obj;
            if (lib_strcasecmp(o->vt[2].fn((char *)o + o->vt[2].delta), name) == 0) {
                if (isDefault) {
                    Obj *p = FUN_00386628(l, k)->obj;
                    FUN_0016b868(p, count[kind(p)]);
                    count[kind(p)]--;
                } else {
                    FUN_0016b868(FUN_00386628(l, k)->obj, next++);
                }
            }
        }
        k++;
        asm("" : : : "memory"); /* sem instrução: mantém o k++ antes da releitura de l->n */
    }
    return next;
}
