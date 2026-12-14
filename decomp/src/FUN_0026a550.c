/* g++ 2.95 deleting destructor shape (hypothesis). */
extern char D_003BCAE0[];
extern void FUN_001887d0(void *, int);
extern void FUN_0017b3b0(void *);

void FUN_0026a550(char *self, int flags)
{
    *(char **)(self + 0) = D_003BCAE0;
    FUN_001887d0(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
