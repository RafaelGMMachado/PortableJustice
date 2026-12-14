extern char D_003BFED8[];
extern void FUN_001887d0(char *, int);
extern void FUN_0017b3b0(char *);
extern void FUN_002bf9a0(char *, int);

void FUN_002b54b8(char *self, int flags)
{
    *(char **)(self + 0) = D_003BFED8;
    FUN_002bf9a0(self + 0x58, 2);
    FUN_001887d0(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
