extern char D_003C5D08[];
extern void FUN_002c0388(char *, int);
extern void FUN_0017b3b0(char *);
extern void FUN_002b7b78(char *, int);

extern void FUN_001a5b18(void *, int);
void FUN_0039c578(char *self, int flags)
{
    *(char **)(self + 0) = D_003C5D08;
    FUN_001a5b18((void *)((char *)self + 0x4E8), 2);
    FUN_001a5b18((void *)((char *)self + 0x4A4), 2);
    FUN_002b7b78(self + 0x488, 2);
    FUN_002c0388(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
