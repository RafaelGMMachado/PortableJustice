extern char D_003C2538[];
extern void FUN_00108510(char *, int);
extern void FUN_00174b78(char *);
extern void FUN_0026c598(char *, int);
extern void FUN_0017b3b0(char *);

void FUN_002a4070(char *self, int flags)
{
    *(char **)self = D_003C2538;
    FUN_00108510(self + 0x13C, 2);
    FUN_00174b78(self + 0x118);
    FUN_0026c598(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
