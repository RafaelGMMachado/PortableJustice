/* g++ 2.95 deleting destructor shape (hypothesis). */
extern char D_003C2B08[];
extern void FUN_00174b78(void *);
extern void FUN_0017c7e8(void *);

void FUN_003991a0(char *self, int flags)
{
    *(char **)(self + 16) = D_003C2B08;
    FUN_00174b78(self + 4);
    FUN_00174b78(self);
    if (flags & 1)
        FUN_0017c7e8(self);
}
