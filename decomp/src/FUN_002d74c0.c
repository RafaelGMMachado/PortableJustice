extern char D_003C4048[];
extern void FUN_0026c598(char *, int);
extern void FUN_0017b3b0(char *);
extern void FUN_00108510(char *, int);

void FUN_002d74c0(char *self, int flags)
{
    *(char **)(self + 0) = D_003C4048;
    FUN_00108510(self + 0x160, 2);
    FUN_0026c598(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
