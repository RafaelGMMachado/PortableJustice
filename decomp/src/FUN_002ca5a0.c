struct VT {
    char p0[8];
    short o1; short q1; float *(*f1)(void *);
    char p1[8];
    short o3; short q3; int (*f3)(void *);
};
struct O { struct VT *vt; };
extern short FUN_00142d70(float, float);

int FUN_002ca5a0(struct O *o, float *p)
{
    float dy;
    int d;
    dy = p[1] - o->vt->f1((char *)o + o->vt->o1)[1];
    d = (short)(FUN_00142d70(dy, p[0] - o->vt->f1((char *)o + o->vt->o1)[0]) - o->vt->f3((char *)o + o->vt->o3));
    return (int)((d < 0 ? -d : d) * 0.005493247881531715f);
}
