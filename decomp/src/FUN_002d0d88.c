extern void FUN_002cdbd0(void *, int);
struct S { char pad0[1284]; int a; int b; char pad1[8]; int c; char pad2[64]; int d; };
void FUN_002d0d88(struct S *o, int flag) {
    o->d = 1;
    o->b = o->a;
    o->a = 7;
    o->c = 0;
    if (flag) {
        FUN_002cdbd0(o, 1);
    } else {
        FUN_002cdbd0(o, 2);
    }
}
