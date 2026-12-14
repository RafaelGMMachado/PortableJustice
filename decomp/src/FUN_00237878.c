extern char D_003BAFA8[];
extern void FUN_0019f3d0(char *, int);
extern void FUN_0017b3b0(char *);
extern void FUN_0038d260(char *, int);

void FUN_00237878(char *self, int flags)
{
    *(char **)(self + 44) = D_003BAFA8;
    FUN_0038d260(self + 0x40, 2);
    FUN_0019f3d0(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
