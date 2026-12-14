extern char D_003C6980[];
extern void FUN_002c0388(char *, int);
extern void FUN_0017b3b0(char *);
extern void FUN_003112e8(char *, int);

void FUN_00313048(char *self, int flags)
{
    *(char **)(self + 0) = D_003C6980;
    FUN_003112e8(self + 0x4E0, 2);
    FUN_002c0388(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
