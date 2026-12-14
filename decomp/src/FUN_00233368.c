/* g++ 2.95 deleting destructor shape (hypothesis). */
extern char D_003BACA8[];
extern void FUN_0019f3d0(void *, int);
extern void FUN_0017b3b0(void *);
extern void FUN_00174b78(void *);

void FUN_00233368(char *self, int flags)
{
    *(char **)(self + 44) = D_003BACA8;
    FUN_00174b78(self + 0x44);
    FUN_0019f3d0(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
