extern char D_003C3138[];
extern void FUN_002b9aa8(char *, int);
extern void FUN_0017c7e8(char *);

extern void FUN_002bcf58(void *, int);
void FUN_002bf280(char *self, int flags)
{
    *(char **)self = D_003C3138;
    FUN_002bcf58((void *)((char *)self + 0x120), 2);
    FUN_002b9aa8(self + 4, 2);
    if (flags & 1)
        FUN_0017c7e8(self);
}
