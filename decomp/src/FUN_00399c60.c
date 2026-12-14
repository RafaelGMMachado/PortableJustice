/* g++ 2.95 deleting destructor shape (hypothesis). */
extern char D_003C0048[];
extern void FUN_001887d0(void *, int);
extern void FUN_0017b3b0(void *);

void FUN_00399c60(char *self, int flags)
{
    *(char **)(self + 0) = D_003C0048;
    FUN_001887d0(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
