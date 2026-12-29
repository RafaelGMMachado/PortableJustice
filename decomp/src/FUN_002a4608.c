struct VEnt { short delta; short index; void *(*fn)(); };
struct VEntF { short delta; short index; float (*fn)(); };
struct Obj { struct VEnt *vt; };
float FUN_002a4608(struct Obj *o)
{
    struct Obj *p = (struct Obj *)o->vt[41].fn((char *)o + o->vt[41].delta);
    return ((struct VEntF *)p->vt)[11].fn((char *)p + p->vt[11].delta);
}
