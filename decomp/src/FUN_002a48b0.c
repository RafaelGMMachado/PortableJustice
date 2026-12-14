/* g++ 2.95 deleting destructor shape (hypothesis). */
extern char D_003C23C0[];
extern void FUN_002a4070(void *, int);
extern void FUN_0017b3b0(void *);
extern void FUN_00174b78(void *);

void FUN_002a48b0(char *self, int flags)
{
    *(char **)(self + 0) = D_003C23C0;
    FUN_00174b78((void *)((char *)self + 0x188));
    FUN_00174b78((void *)((char *)self + 0x184));
    FUN_00174b78(self + 0x180);
    FUN_002a4070(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
