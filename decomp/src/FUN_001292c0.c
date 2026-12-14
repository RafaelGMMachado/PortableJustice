typedef struct V { short d; short i; void *(*f)(); } V;
typedef struct O { V *vt; } O;
typedef struct P { char pad[8]; V *vt; } P;
extern void *FUN_0017b380(int);
extern P *FUN_001293c0(float, float, void *, O *, int, int, int, int, int);

int FUN_001292c0(O *o, int a, int b, int c, int d, int e, float x, float y)
{
    P *s;
    O *q;
    s = FUN_001293c0(x, y, FUN_0017b380(0x38), o, a, b, c, d, e);
    q = o->vt[42].f((char *)o + o->vt[42].d);
    if (q->vt[2].f((char *)q + q->vt[2].d, s) != 0) {
        return 1;
    }
    if (s != 0) {
        s->vt[21].f((char *)s + s->vt[21].d, 3);
    }
    return 0;
}
