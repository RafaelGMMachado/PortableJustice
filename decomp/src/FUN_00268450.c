extern char D_003BC288[];
extern void FUN_001887d0(char *, int);
extern void FUN_0017b3b0(char *);
extern void FUN_00267cf0(char *, int);

extern void FUN_002bf9a0(void *, int);
extern void FUN_002bf3d8(void *, int);
extern void FUN_002bf598(void *, int);
void FUN_00268450(char *self, int flags)
{
    *(char **)(self + 0) = D_003BC288;
    FUN_002bf9a0((void *)((char *)self + 0x328), 2);
    FUN_002bf598((void *)((char *)self + 0x2C8), 2);
    FUN_002bf3d8((void *)((char *)self + 0x298), 2);
    FUN_00267cf0(self + 0x58, 2);
    FUN_001887d0(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
