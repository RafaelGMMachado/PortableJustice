extern char D_003BC118[];
extern void FUN_001887d0(char *, int);
extern void FUN_0017b3b0(char *);
extern void FUN_002bf280(char *, int);

extern void FUN_002bf9a0(void *, int);
extern void FUN_002bf3d8(void *, int);
void FUN_00268aa8(char *self, int flags)
{
    *(char **)(self + 0) = D_003BC118;
    FUN_002bf9a0((void *)((char *)self + 0x1BC), 2);
    FUN_002bf3d8((void *)((char *)self + 0x180), 2);
    FUN_002bf280(self + 0x58, 2);
    FUN_001887d0(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
