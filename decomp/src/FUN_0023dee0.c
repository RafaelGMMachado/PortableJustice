/* g++ 2.95 deleting destructor shape (hypothesis). */
extern char D_003BB338[];
extern void FUN_0019f3d0(void *, int);
extern void FUN_0017b3b0(void *);
extern void FUN_00174b78(void *);

void FUN_0023dee0(char *self, int flags)
{
    *(char **)(self + 44) = D_003BB338;
    FUN_00174b78(self + 0x48);
    FUN_0019f3d0(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
