extern char D_003C37E0[];
extern void FUN_001887d0(char *, int);
extern void FUN_0017b3b0(char *);
extern void FUN_002bf3d8(char *, int);

extern void FUN_002bf9a0(void *, int);
extern void FUN_002b7b78(void *, int);
extern void FUN_002b6c10(void *, int);
void FUN_002c1170(char *self, int flags)
{
    *(char **)(self + 0) = D_003C37E0;
    FUN_002bf9a0((void *)((char *)self + 0xC0), 2);
    FUN_002b6c10((void *)((char *)self + 0x9C), 2);
    FUN_002b7b78((void *)((char *)self + 0x88), 2);
    FUN_002bf3d8(self + 0x58, 2);
    FUN_001887d0(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
