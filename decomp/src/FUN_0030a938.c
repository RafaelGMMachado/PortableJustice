struct V3 { float x, y, z; };
struct VT {
    char p0[0x18];
    short o3; short q3; short (*f3)(void *);
    short o4; short q4; void (*f4)(void *, short);
};
struct O { struct VT *vt; };
extern short FUN_00142d70(float, float);
extern short FUN_001440e0(short, short, float, float, float);

void FUN_0030a938(struct O *o, struct V3 *p, float scale)
{
    struct V3 v;
    short a;
    short r;
    v = *p;
    a = o->vt->f3((char *)o + o->vt->o3);
    r = FUN_001440e0(a, FUN_00142d70(v.y, v.x), scale, -1.0f, -1.0f);
    o->vt->f4((char *)o + o->vt->o4, r);
}
