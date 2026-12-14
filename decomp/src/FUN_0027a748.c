/* g++ 2.95 deleting destructor shape (hypothesis). */
extern char D_003BE530[];
extern void FUN_002535a0(void *, int);
extern void FUN_0017b3b0(void *);

void FUN_0027a748(char *self, int flags)
{
    *(char **)(self + 0) = D_003BE530;
    FUN_002535a0(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
