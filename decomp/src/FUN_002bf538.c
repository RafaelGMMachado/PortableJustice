extern char D_003C3008[];
extern void FUN_003955d0(char *);
extern void FUN_0019d000(char *);

char *FUN_002bf538(char *self)
{
    FUN_003955d0(self);
    *(int *)(self + 4) = 0;
    *(char **)self = D_003C3008;
    FUN_0019d000(self + 8);
    FUN_0019d000(self + 0x14);
    *(int *)(self + 0x20) = 0;
    FUN_0019d000(self + 0x24);
    FUN_0019d000(self + 0x30);
    *(int *)(self + 0x3C) = 0;
    return self;
}
