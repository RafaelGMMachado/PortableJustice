extern char D_003BC670[];
extern void FUN_002bd120(char *, int);
extern void FUN_002661d0(char *, int);
extern void FUN_002b9aa8(char *, int);
extern void FUN_00266028(char *, int);
extern void FUN_002ba0a8(char *, int);
extern void FUN_0017c7e8(char *);

void FUN_00266be0(char *self, int flags)
{
    *(char **)self = D_003BC670;
    FUN_002bd120((void *)((char *)self + 0x168), 2);
    FUN_002ba0a8(self + 0x140, 2);
    FUN_00266028(self + 0x130, 2);
    FUN_002b9aa8(self + 0x14, 2);
    FUN_002661d0(self + 4, 2);
    if (flags & 1)
        FUN_0017c7e8(self);
}
