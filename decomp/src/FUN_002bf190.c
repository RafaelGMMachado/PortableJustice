extern char D_003C31B8[];
extern void FUN_002b6420(char *, int);
extern void FUN_002b9aa8(char *, int);
extern void FUN_0017c7e8(char *);
void FUN_002bf190(char *self, int flags)
{
    *(char **)self = D_003C31B8;
    FUN_002b6420(self + 0x124, 2);
    FUN_002b9aa8(self + 8, 2);
    if (flags & 1)
        FUN_0017c7e8(self);
}
