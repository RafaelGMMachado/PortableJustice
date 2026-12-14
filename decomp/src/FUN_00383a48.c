extern char D_003B4C48[];
extern void FUN_0011b3b8(char *, int);
extern void FUN_0017b3b0(char *);
extern void FUN_002bf3d8(char *, int);

void FUN_00383a48(char *self, int flags)
{
    *(char **)(self + 8) = D_003B4C48;
    FUN_002bf3d8(self + 0x10, 2);
    FUN_0011b3b8(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
