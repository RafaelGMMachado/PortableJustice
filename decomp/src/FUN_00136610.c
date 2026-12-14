struct VEnt { short delta; short idx; void *fn; };
struct O { struct VEnt *vt; };
extern void *FUN_0017b380(int);
extern void *FUN_00382dc0(void);
extern void *FUN_001366d0(void *, struct O *);

int FUN_00136610(struct O *o)
{
    char *t;
    struct VEnt *e;
    void *n;
    void *r;
    struct O *u;
    t = ((char *(*)(void *))o->vt[42].fn)((char *)o + o->vt[42].delta);
    e = (*(struct O *)t).vt + 4;
    t += e->delta;
    r = FUN_00382dc0();
    if (((int (*)(void *, void *))e->fn)(t, r) != 0)
        return 0;
    n = FUN_001366d0(FUN_0017b380(0x44), o);
    u = ((struct O *(*)(void *))o->vt[42].fn)((char *)o + o->vt[42].delta);
    ((void (*)(void *, void *))u->vt[2].fn)((char *)u + u->vt[2].delta, n);
    return 1;
}
