struct VT {
    char p0[8];
    short o1; short q1; float *(*f1)(void *);
    char p1[8];
    short o3; short q3; int (*f3)(void *);
};
struct O { struct VT *vt; };
struct V2 { float x, y, z, w; };
extern float FUN_00142d50(int);
extern float FUN_00142c98(int);

float FUN_00187e50(struct O *o, float *p)
{
    struct V2 dir;
    struct V2 d;
    float c, s, x, y;
    c = FUN_00142d50(o->vt->f3((char *)o + o->vt->o3));
    s = FUN_00142c98(o->vt->f3((char *)o + o->vt->o3));
    dir.x = c; dir.y = -s;
    x = p[0] - o->vt->f1((char *)o + o->vt->o1)[0];
    y = p[1] - o->vt->f1((char *)o + o->vt->o1)[1];
    d.x = x; d.y = y;
    return x * dir.x + y * dir.y;
}
