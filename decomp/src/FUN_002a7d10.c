/* g++ 2.95 deleting destructor shape (hypothesis). */
extern char D_003C20E0[];
extern void FUN_001887d0(void *, int);
extern void FUN_0017b3b0(void *);
struct VEnt { short delta; short index; void (*fn)(); };

void FUN_002a7d10(char *self, int flags)
{
    char *o;

    *(char **)(self + 0) = D_003C20E0;
    o = *(char **)(self + 0x58);
    if (o) {
        struct VEnt *vt = *(struct VEnt **)(o + 0x4);
        vt[1].fn(o + vt[1].delta, 3);
    }
    *(int *)((char *)self + 0x58) = 0;
    FUN_001887d0(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
