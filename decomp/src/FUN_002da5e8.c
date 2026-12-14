extern void FUN_002cb100(void *, char *);
extern void FUN_002cb4d0(void *);
extern void FUN_002ca790(void *, int, int);
extern char D_003E7870[];
struct S { char pad0[1160]; int a; char pad1[4]; int b; char pad2[4]; int c; };
void FUN_002da5e8(struct S *o) { o->b = 0; o->a = 2; FUN_002cb4d0(o); FUN_002cb100(o, D_003E7870); o->c = 0; FUN_002ca790(o, 3, 0); }
