extern char D_003C1D80[];
extern void FUN_0026c598(char *, int);
extern void FUN_0017b3b0(char *);
extern void FUN_002bf3d8(char *, int);

void FUN_002ac250(char *self, int flags)
{
    *(char **)(self + 0) = D_003C1D80;
    FUN_002bf3d8(self + 0x120, 2);
    FUN_0026c598(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
