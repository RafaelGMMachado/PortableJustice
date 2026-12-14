extern char D_003C65E8[];
extern void FUN_0039d4d0(char *, int);
extern void FUN_0039d3f0(char *, int);
extern void FUN_0039d460(char *, int);
extern void FUN_0039d540(char *, int);
extern void FUN_0017c7e8(char *);

extern void FUN_0039d5b0(void *, int);
extern void FUN_0039d718(void *, int);
void FUN_0039d620(char *self, int flags)
{
    *(char **)((char *)self + 0x4) = D_003C65E8;
    FUN_0039d5b0((void *)((char *)self + 0x84), 2);
    FUN_0039d718((void *)((char *)self + 0x6C), 2);
    FUN_0039d540(self + 0x54, 2);
    FUN_0039d4d0(self + 0x3C, 2);
    FUN_0039d460(self + 0x24, 2);
    FUN_0039d3f0(self + 8, 2);
    if (flags & 1)
        FUN_0017c7e8(self);
}
