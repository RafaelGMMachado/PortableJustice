/* g++ 2.95 deleting destructor shape (hypothesis). */
extern char D_003BFD68[];
extern void FUN_001887d0(void *, int);
extern void FUN_0017b3b0(void *);
extern void FUN_00174b78(void *);

void FUN_002a05f8(char *self, int flags)
{
    *(char **)(self + 0) = D_003BFD68;
    FUN_00174b78((void *)((char *)self + 0x6C));
    FUN_00174b78(self + 0x68);
    FUN_001887d0(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
