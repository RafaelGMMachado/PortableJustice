extern void FUN_00174b78(void *);
extern void FUN_0017c7e8(void *);
extern char D_003B7F38[];
void FUN_0038dc00(char *self, int flags)
{
    *(char **)(self + 0xC) = D_003B7F38;
    FUN_00174b78(self + 20);
    if (flags & 1)
        FUN_0017c7e8(self);
}
