struct VEnt { short delta; short index; char *(*fn)(char *); };
struct W { struct VEnt *vt; };
extern struct W *FUN_0025a298(char *);

char *FUN_002ba908(char *o)
{
    char *r;
    if (*(int *)(o + 0x14) == 0) {
        struct W *w = FUN_0025a298(o + 4);
        r = w->vt[1].fn((char *)w + w->vt[1].delta);
    } else {
        r = o + 8;
    }
    return r;
}
