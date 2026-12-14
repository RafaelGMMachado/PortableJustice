/* g++ 2.95 deleting destructor shape (hypothesis). */
extern char D_003BA040[];
extern void FUN_001887d0(void *, int);
extern void FUN_0017b3b0(void *);
extern void FUN_00174b78(void *);
extern void FUN_001730e0(void *, int);

void FUN_0021e988(char *self, int flags)
{
    *(char **)(self + 0) = D_003BA040;
    FUN_00174b78(self + 0xB8);
    FUN_001730e0(self + 0x7C, 2);
    FUN_001887d0(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
