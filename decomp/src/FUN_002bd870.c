extern char D_003C3238[];
extern void FUN_002bd120(char *, int);
extern void FUN_002ba0a8(char *, int);
extern void FUN_002b6420(char *, int);
extern void FUN_002bb3a0(char *, int);
extern void FUN_002b9aa8(char *, int);
extern void FUN_0017c7e8(char *);

void FUN_002bd870(char *self, int flags)
{
    *(char **)self = D_003C3238;
    FUN_002bd120(self + 0x274, 2);
    FUN_002bd120(self + 0x214, 2);
    FUN_002ba0a8(self + 0x1F0, 2);
    FUN_002b6420(self + 0x158, 2);
    FUN_002bb3a0(self + 0x120, 2);
    FUN_002b9aa8(self + 4, 2);
    if (flags & 1)
        FUN_0017c7e8(self);
}
