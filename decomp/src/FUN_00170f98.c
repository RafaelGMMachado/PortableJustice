typedef short s16;

typedef struct VE { s16 delta; s16 index; void (*fn)(); } VE;
typedef struct Obj { char pad0[0x524]; float f524; char pad528[0x64C - 0x528]; VE *vt; } Obj;
typedef struct Node { int key; Obj *obj; int dirty; } Node;
typedef struct List { int a; unsigned int n; char pad8[0x20 - 8]; Obj *cur; } List;

extern signed char D_003F78BF;
extern int D_003FAC48;
extern int D_003FAC4C;
extern int D_003FABF8;
asm(".extern D_003FABF8, 4");
extern int FUN_0010a648(int);
extern Node *FUN_00386628(List *, unsigned int);
extern void FUN_00170c10(List *, int);

#define VCALL0(o, k) ((void (*)(void *))(o)->vt[k].fn)((char *)(o) + (o)->vt[k].delta)

void FUN_00170f98(List *l)
{
    unsigned int i;

    if (D_003F78BF == 0 && D_003FAC48 == 0 && D_003FAC4C == 0
        && (FUN_0010a648(D_003FABF8) == 1 || FUN_0010a648(D_003FABF8) == 3
            || FUN_0010a648(D_003FABF8) == 2 || FUN_0010a648(D_003FABF8) == 0xB)) {
        for (i = 0; i < l->n; i++) {
            if (FUN_00386628(l, i)->dirty == 1) {
                FUN_00386628(l, i)->dirty = 0;
                if (l->cur != 0) {
                    Obj *o = FUN_00386628(l, i)->obj;
                    ((void (*)(void *, Obj *))o->vt[17].fn)((char *)o + o->vt[17].delta, l->cur);
                } else {
                    Obj *o = FUN_00386628(l, i)->obj;
                    VCALL0(o, 18);
                }
            }
            if (l->cur == 0 || l->cur == FUN_00386628(l, i)->obj) {
                Obj *o = FUN_00386628(l, i)->obj;
                VCALL0(o, 10);
                if (FUN_00386628(l, i)->obj->f524 == 0.0f) {
                    FUN_00170c10(l, FUN_00386628(l, i)->key);
                    i--;
                }
            }
        }
    }
}
