extern char D_003BA670[];
extern void FUN_0019f3d0(char *, int);
extern void FUN_0017b3b0(char *);
extern void FUN_001f5e78(char *, int);

void FUN_00228928(char *self, int flags)
{
    *(char **)(self + 44) = D_003BA670;
    FUN_001f5e78(self + 0x30, 2);
    FUN_0019f3d0(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
