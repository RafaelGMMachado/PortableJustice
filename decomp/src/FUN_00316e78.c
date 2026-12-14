extern char D_003C6DD0[];
extern void FUN_002bf190(char *, int);
extern void FUN_00174b78(char *);
extern void FUN_0026c598(char *, int);
extern void FUN_0017b3b0(char *);

void FUN_00316e78(char *self, int flags)
{
    *(char **)self = D_003C6DD0;
    FUN_002bf190(self + 0x214, 2);
    FUN_00174b78(self + 0x15C);
    FUN_0026c598(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
