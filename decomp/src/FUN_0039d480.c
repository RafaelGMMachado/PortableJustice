extern char D_003C66E8[];
extern char D_003C6748[];
extern void FUN_0025a200(char *, int);

char *FUN_0039d480(char *self)
{
    *(int *)self = 0;
    *(int *)(self + 4) = 0;
    *(char **)(self + 0x14) = D_003C6748;
    FUN_0025a200(self + 4, 0);
    *(char **)(self + 0x14) = D_003C66E8;
    return self;
}
