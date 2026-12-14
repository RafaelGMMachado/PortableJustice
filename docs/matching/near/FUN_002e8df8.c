extern void FUN_002cae10(void *, char *);
extern void FUN_002cbd38(float, float, void *);
extern char D_003E83C8[];
extern float D_003FBCC4;
struct S { char pad0[1164]; int g; char pad_a[4]; int h; char pad1[20]; int a; int b; char pad2[8]; int c; char pad3[8]; int i; char pad4[12]; int d; int e; int f; };
void FUN_002e8df8(struct S *o) {
    o->c = 0;
    o->b = o->a;
    o->a = 8;
    FUN_002cae10(o, D_003E83C8);
    o->g = 0;
    o->e = 0;
    o->i = 0;
    FUN_002cbd38(D_003FBCC4, 3.0f, (o->h = 1, o->d = 255, o->f = 30, o));
}
