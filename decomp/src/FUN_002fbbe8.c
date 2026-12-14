extern char D_003C53C8[];
extern void FUN_001887d0(char *, int);
extern void FUN_0017b3b0(char *);
extern void FUN_002bf3d8(char *, int);

extern void FUN_002b6c10(void *, int);
extern void FUN_002b7b78(void *, int);
extern void FUN_002bf190(void *, int);
void FUN_002fbbe8(char *self, int flags)
{
    *(char **)(self + 0) = D_003C53C8;
    FUN_002b6c10((void *)((char *)self + 0x278), 2);
    FUN_002bf190((void *)((char *)self + 0xBC), 2);
    FUN_002b7b78((void *)((char *)self + 0xA8), 2);
    FUN_002bf3d8(self + 0x78, 2);
    FUN_001887d0(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
