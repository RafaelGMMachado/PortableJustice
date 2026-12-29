typedef short s16;

typedef struct VE { s16 delta; s16 index; void (*fn)(void *); } VE;
typedef struct Obj { char pad0[0x524]; float f524; char pad528[0x64C - 0x528]; VE *vt; } Obj;
typedef struct Node { int key; Obj *obj; } Node;
typedef struct List { int a; int n; char pad8[0x20 - 8]; Obj *cur; } List;

extern signed char D_003F78BF;
extern int D_003FAC48;
extern int D_003FAC4C;
extern int D_003FABF8;
asm(".extern D_003FABF8, 4");
extern int FUN_0010a648(int);
extern int FUN_0014fd40(void);
extern Node *FUN_00386628(List *, int);

void FUN_00171170(List *l)
{
    int i;

    if (D_003F78BF == 0 && D_003FAC48 == 0 && D_003FAC4C == 0
        && (FUN_0010a648(D_003FABF8) == 1 || FUN_0010a648(D_003FABF8) == 3
            || FUN_0010a648(D_003FABF8) == 2 || FUN_0014fd40() != 0)) {
        for (i = l->n - 1; i >= 0; i--) {
            if (l->cur == 0 || l->cur == FUN_00386628(l, i)->obj) {
                if (FUN_00386628(l, i)->obj->f524 != 0.0f) {
                    Obj *o = FUN_00386628(l, i)->obj;
                    o->vt[11].fn((char *)o + o->vt[11].delta);
                }
            }
        }
    }
}
