extern void FUN_002cae10(void *, char *);
extern char D_003E8450[];
struct S { char pad0[1196]; int a; int b; char pad1[8]; int c; char pad2[24]; int d; int e; int f; };
void FUN_002e8960(struct S *o) {
    int t;
    o->c = 0;
    o->b = o->a;
    o->a = 7;
    FUN_002cae10(o, D_003E8450);
    t = 30;
    o->f = 255;
    o->d = t;
    o->e = 0;
}
