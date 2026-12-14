extern void FUN_00174b78(void *);
extern void FUN_0017c7e8(void *);
extern char D_003B7E18[];
void func_0038D9E8(char *self, int flags)
{
    *(char **)(self + 0xC) = D_003B7E18;
    FUN_00174b78(self + 16);
    if (flags & 1)
        FUN_0017c7e8(self);
}
