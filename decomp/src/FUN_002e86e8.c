extern void FUN_002e8880(void *);
extern void FUN_002ca790(void *, int, int);
extern void FUN_002cb580(void *, float);
struct S { char pad0[1196]; int a; int b; char pad1[8]; int c; };
void FUN_002e86e8(struct S *o) {
    o->c = 0;
    o->b = o->a;
    o->a = 11;
    FUN_002e8880(o);
    FUN_002ca790(o, 3, 0);
    FUN_002cb580(o, 4000.0f);
}
