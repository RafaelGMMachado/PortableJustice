/* g++ 2.95 deleting destructor shape (hypothesis). */
extern char D_003BD0C0[];
extern void FUN_0026c598(void *, int);
extern void FUN_0017b3b0(void *);

void FUN_0026ffd8(char *self, int flags)
{
    *(char **)(self + 0) = D_003BD0C0;
    FUN_0026c598(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
