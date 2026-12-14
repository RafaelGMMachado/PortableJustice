/* g++ 2.95 deleting destructor shape (hypothesis). */
extern char D_003C1920[];
extern void FUN_002c1170(void *, int);
extern void FUN_0017b3b0(void *);
extern void FUN_00174b78(void *);

void FUN_002abd58(char *self, int flags)
{
    *(char **)(self + 0) = D_003C1920;
    FUN_00174b78(self + 0xD8);
    FUN_002c1170(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
