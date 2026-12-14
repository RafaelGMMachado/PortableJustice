extern char D_003BC3F8[];
extern void FUN_002ba0a8(char *, int);
extern void FUN_002bd120(char *, int);
extern void FUN_002bd120(char *, int);
extern void FUN_002b9aa8(char *, int);
extern void FUN_002bb3a0(char *, int);
extern void FUN_0017c7e8(char *);

void FUN_00267cf0(char *self, int flags)
{
    *(char **)self = D_003BC3F8;
    FUN_002ba0a8(self + 0x218, 2);
    FUN_002bd120(self + 0x1B8, 2);
    FUN_002bd120(self + 0x158, 2);
    FUN_002b9aa8(self + 0x3C, 2);
    FUN_002bb3a0(self + 4, 2);
    if (flags & 1)
        FUN_0017c7e8(self);
}
