struct VT {
    char p0[0x58];
    short o1; short q1; int (*f1)(void *);
    char p1[8];
    short o2; short q2; int (*f2)(void *);
};
struct O { struct VT *vt; };
#ifdef __mips__
extern void FUN_001ad6f8(int, float, int, int, int, int, int);
#else
extern void FUN_001ad6f8(int, int, int, int, int, int, float);
#endif

void FUN_001ade60(int a, struct O *p, struct O *q, int b, float k)
{
    int x0 = p->vt->f1((char *)p + p->vt->o1);
    int x1 = p->vt->f2((char *)p + p->vt->o2);
    int y0 = q->vt->f1((char *)q + q->vt->o1);
    int y1 = q->vt->f2((char *)q + q->vt->o2);
#ifdef __mips__
    FUN_001ad6f8(a, k, x0, x1, y0, y1, b);
#else
    FUN_001ad6f8(a, x0, x1, y0, y1, b, k);
#endif
}
