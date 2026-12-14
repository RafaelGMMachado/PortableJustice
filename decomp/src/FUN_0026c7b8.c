struct VEnt { short delta; short index; void *(*fn)(void *); };
struct VEntI { short delta; short index; int (*fn)(void *); };
struct O { struct VEnt *vt; char pad[0x100]; int cnt; };

void FUN_0026c7b8(struct O *o)
{
    struct O *p = (struct O *)o->vt[38].fn((char *)o + o->vt[38].delta);
    int r = ((struct VEntI *)p->vt)[9].fn((char *)p + ((struct VEntI *)p->vt)[9].delta);
    if (r == 0) {
        int n = o->cnt + 1;
        o->cnt = n;
        if (n >= 0x3D) o->cnt = 0x3C;
    } else {
        o->cnt = o->cnt - 1;
    }
}
