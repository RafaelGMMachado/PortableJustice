typedef struct V { short d; short i; void *(*f)(); } V;
typedef struct O { V *vt; } O;
typedef struct P { char pad[8]; V *vt; } P;
extern void *FUN_0017b380(int);
extern P *FUN_00137390(void *, O *, int, float, int);
extern void *FUN_00382ef0(void);

int FUN_00137280(O *o, int a, int b, float f)
{
    P *s3 = 0;
    register int bb asm("$19") = b;
    register int aa asm("$20") = a;
    O *p;
    O *q;
    V *v;
    char *x;
    p = o->vt[42].f((char *)o + o->vt[42].d);
    v = p->vt + 4;
    x = (char *)p + v->d;
    if (v->f(x, FUN_00382ef0()) == 0) {
        s3 = FUN_00137390(FUN_0017b380(24), o, aa, f, bb);
        q = o->vt[42].f((char *)o + o->vt[42].d);
        if (q->vt[2].f((char *)q + q->vt[2].d, s3) != 0) {
            return 1;
        }
        if (s3 != 0) {
            s3->vt[21].f((char *)s3 + s3->vt[21].d, 3);
        }
    }
    return 0;
}
