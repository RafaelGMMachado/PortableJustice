extern char D_003BCC58[];
extern void FUN_002535a0(char *, int);
extern void FUN_0017b3b0(char *);
extern void FUN_001730e0(char *, int);

void FUN_0026aa88(char *self, int flags)
{
    *(char **)(self + 0) = D_003BCC58;
    FUN_001730e0(self + 0xB4, 2);
    FUN_002535a0(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
