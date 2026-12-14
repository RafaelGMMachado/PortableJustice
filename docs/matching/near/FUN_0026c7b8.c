struct VEnt { short delta; short index; void *(*fn)(void *); };
struct O { struct VEnt *vt; char pad[0x100]; int cnt; };

void FUN_0026c7b8(struct O *o)
{
    struct O *p = (struct O *)o->vt[38].fn((char *)o + o->vt[38].delta);
    int r = (int)((struct VEnt *)p->vt)[9].fn((char *)p + ((struct VEnt *)p->vt)[9].delta);
    int c = o->cnt;
    int n;
    if (r == 0) {
        n = c + 1;
        o->cnt = n;
        if (n >= 0x3D) {
            n = 0x3C;
            goto st;
        }
    } else {
        n = c - 1;
st:
        o->cnt = n;
    }
}
