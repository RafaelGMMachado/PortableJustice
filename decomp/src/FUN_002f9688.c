extern char D_003C4D60[];
extern void FUN_001887d0(char *, int);
extern void FUN_0017b3b0(char *);
extern void FUN_001a5b18(char *, int);

void FUN_002f9688(char *self, int flags)
{
    *(char **)(self + 0) = D_003C4D60;
    FUN_001a5b18(self + 0x74, 2);
    FUN_001887d0(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
