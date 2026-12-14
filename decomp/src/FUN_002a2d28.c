/* g++ 2.95 deleting destructor shape (hypothesis). */
extern char D_003C2820[];
extern void FUN_0026c598(void *, int);
extern void FUN_0017b3b0(void *);
extern void FUN_00174b78(void *);

void FUN_002a2d28(char *self, int flags)
{
    *(char **)(self + 0) = D_003C2820;
    FUN_00174b78(self + 0x118);
    FUN_0026c598(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
