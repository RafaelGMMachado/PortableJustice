extern void FUN_00174b78(void *);
extern void FUN_0017c7e8(void *);
extern char D_003C6748[];
void FUN_0039d718(char *self, int flags)
{
    *(char **)(self + 0x14) = D_003C6748;
    FUN_00174b78(self + 4);
    if (flags & 1)
        FUN_0017c7e8(self);
}
