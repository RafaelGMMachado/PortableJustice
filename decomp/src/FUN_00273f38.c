extern char D_003BD5F8[];
extern void FUN_00273a30(char *, int);
extern void FUN_0017c7e8(char *);

extern void FUN_002b6420(void *, int);
void FUN_00273f38(char *self, int flags)
{
    *(char **)self = D_003BD5F8;
    FUN_002b6420((void *)((char *)self + 0x10), 2);
    FUN_00273a30(self + 4, 2);
    if (flags & 1)
        FUN_0017c7e8(self);
}
