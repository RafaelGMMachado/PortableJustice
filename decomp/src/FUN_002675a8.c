extern char D_003BC478[];
extern void FUN_001887d0(char *, int);
extern void FUN_0017b3b0(char *);
extern void FUN_002b6c10(char *, int);

extern void FUN_002bf9a0(void *, int);
extern void FUN_00266be0(void *, int);
extern void FUN_002bf598(void *, int);
extern void FUN_002bf3d8(void *, int);
void FUN_002675a8(char *self, int flags)
{
    *(char **)(self + 0) = D_003BC478;
    FUN_002bf9a0((void *)((char *)self + 0x2B0), 2);
    FUN_002bf598((void *)((char *)self + 0x268), 2);
    FUN_002bf3d8((void *)((char *)self + 0x238), 2);
    FUN_00266be0((void *)((char *)self + 0x70), 2);
    FUN_002b6c10(self + 0x58, 2);
    FUN_001887d0(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
