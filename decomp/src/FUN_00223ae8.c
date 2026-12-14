extern char D_003BA378[];
extern void FUN_0019f3d0(char *, int);
extern void FUN_0017b3b0(char *);
extern void FUN_001730e0(char *, int);

void FUN_00223ae8(char *self, int flags)
{
    *(char **)(self + 44) = D_003BA378;
    FUN_001730e0(self + 0x3C, 2);
    FUN_0019f3d0(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
