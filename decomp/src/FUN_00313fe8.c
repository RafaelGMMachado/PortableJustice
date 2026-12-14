extern void FUN_002cae10(void *, char *);
extern void FUN_002caaf0(void *, int);
extern char D_003EB4C8[];
struct S { char pad0[1196]; int a; int b; char pad1[4]; int c; };
void FUN_00313fe8(struct S *o) {
    o->c = 0;
    o->a = o->b;
    o->b = 11;
    FUN_002cae10(o, D_003EB4C8);
    FUN_002caaf0(o, -1);
}
