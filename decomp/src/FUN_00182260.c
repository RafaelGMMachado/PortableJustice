extern char D_006C7400[];
typedef struct { short delta; short pad; void (*pfn)(char *, int); } VEnt;
typedef struct { char pad[0xA8]; VEnt e; } VTab;
typedef struct { VTab *vt; } VObj;
void FUN_00182260(char *o)
{
    char *p = o;
    if (p != D_006C7400 && p != 0) {
        VTab *t = ((VObj *)p)->vt;
        int delta = t->e.delta;
        void (*f)(char *, int) = t->e.pfn;
        f(p + delta, 3);
    }
}
