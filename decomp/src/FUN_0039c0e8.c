extern char D_003C5AC0[];
extern void FUN_0039c200(char *, int);
extern void FUN_0017c7e8(char *);

extern void FUN_0039c310(void *, int);
extern void FUN_0039c2b0(void *, int);
extern void FUN_0039c258(void *, int);
void FUN_0039c0e8(char *self, int flags)
{
    *(char **)((char *)self + 0x4) = D_003C5AC0;
    FUN_0039c310((void *)((char *)self + 0xF8), 2);
    FUN_0039c2b0((void *)((char *)self + 0xE4), 2);
    FUN_0039c258((void *)((char *)self + 0xD0), 2);
    FUN_0039c200((void *)((char *)self + 0xA8), 2);
    FUN_0039c200(self + 0x80, 2);
    FUN_0039c200(self + 0x58, 2);
    FUN_0039c200(self + 0x30, 2);
    FUN_0039c200(self + 8, 2);
    if (flags & 1)
        FUN_0017c7e8(self);
}
