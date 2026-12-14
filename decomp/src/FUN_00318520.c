/* g++ 2.95 deleting destructor shape (hypothesis). */
extern char D_003C6C60[];
extern void FUN_002c0388(void *, int);
extern void FUN_0017b3b0(void *);
extern void FUN_00174b78(void *);

void FUN_00318520(char *self, int flags)
{
    *(char **)(self + 0) = D_003C6C60;
    FUN_00174b78(self + 0x494);
    FUN_002c0388(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
