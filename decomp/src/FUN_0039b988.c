extern char D_003C5750[];
extern void FUN_0039b968(char *, int);
extern void FUN_0039ba80(char *, int);
extern void FUN_0039b928(char *, int);
extern void FUN_0039b948(char *, int);
extern void FUN_0039bae0(char *, int);
extern void FUN_0017c7e8(char *);

void FUN_0039b988(char *self, int flags)
{
    *(char **)((char *)self + 0x4) = D_003C5750;
    FUN_0039b968((void *)((char *)self + 0xC8), 2);
    FUN_0039bae0(self + 0xB0, 2);
    FUN_0039b948(self + 0x90, 2);
    FUN_0039b928(self + 0x20, 2);
    FUN_0039ba80(self + 8, 2);
    if (flags & 1)
        FUN_0017c7e8(self);
}
