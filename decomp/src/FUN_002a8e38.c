/* g++ 2.95 deleting destructor shape (hypothesis). */
extern char D_003C1048[];
extern void FUN_002c0090(void *, int);
extern void FUN_0017b3b0(void *);

void FUN_002a8e38(char *self, int flags)
{
    *(char **)(self + 0) = D_003C1048;
    FUN_002c0090(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
