/* g++ 2.95 deleting destructor shape (hypothesis). */
extern char D_003C3AC0[];
extern void FUN_002c0388(void *, int);
extern void FUN_0017b3b0(void *);
struct VEnt { short delta; short index; void (*fn)(); };

void FUN_002c3578(char *self, int flags)
{
    char *o;

    *(char **)(self + 0) = D_003C3AC0;
    o = *(char **)(self + 0x488);
    if (o) {
        struct VEnt *vt = *(struct VEnt **)(o + 0x3D0);
        vt[2].fn(o + vt[2].delta, 3);
    *(int *)((char *)self + 0x488) = 0;
    }
    FUN_002c0388(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
