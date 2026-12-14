/* g++ 2.95 deleting destructor shape (hypothesis). */
extern char D_003C3ED8[];
extern void FUN_002c0388(void *, int);
extern void FUN_0017b3b0(void *);
extern void FUN_00174b78(void *);

void FUN_002ccd98(char *self, int flags)
{
    *(char **)(self + 0) = D_003C3ED8;
    FUN_00174b78((void *)((char *)self + 0x500));
    FUN_00174b78(self + 0x4FC);
    FUN_002c0388(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
