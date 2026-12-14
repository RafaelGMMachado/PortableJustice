extern char D_003C3008[];
extern void FUN_0019d090(char *, int);
extern void FUN_0017c7e8(char *);

void FUN_002bf598(char *self, int flags)
{
    *(char **)self = D_003C3008;
    FUN_0019d090(self + 0x30, 2);
    FUN_0019d090(self + 0x24, 2);
    FUN_0019d090(self + 0x14, 2);
    FUN_0019d090(self + 8, 2);
    if (flags & 1)
        FUN_0017c7e8(self);
}
