extern void FUN_002cdbd0(void *, int);
extern void FUN_002caaf0(void *, int);
struct S { char pad0[1284]; int a; int b; char pad1[8]; int c; char pad2[20]; int d; };
void FUN_002cf648(struct S *o, int v) {
    o->d = v;
    FUN_002caaf0(o, 3);
    o->c = 0;
    o->b = o->a;
    o->a = 5;
    FUN_002cdbd0(o, 1);
}
