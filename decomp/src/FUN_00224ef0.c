asm(".extern D_003F8D10, 4");
/* g++ 2.95 deleting destructor shape (hypothesis). */
extern char D_003BA410[];
extern void FUN_0019f3d0(void *, int);
extern void FUN_0017b3b0(void *);
extern void FUN_00174b78(void *);

extern int D_003F8D10;
void FUN_00224ef0(char *self, int flags)
{
    *(char **)(self + 44) = D_003BA410;
    D_003F8D10 = 0;
    FUN_00174b78(self + 0x4C);
    FUN_00174b78((void *)((char *)self + 0x30));
    FUN_0019f3d0(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
