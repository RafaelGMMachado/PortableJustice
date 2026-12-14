extern char D_003BBCC0[];
extern void FUN_001887d0(char *, int);
extern void FUN_0017b3b0(char *);
extern void FUN_002bf3d8(char *, int);

void FUN_002535a0(char *self, int flags)
{
    *(char **)(self + 0) = D_003BBCC0;
    FUN_002bf3d8(self + 0x60, 2);
    FUN_001887d0(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
