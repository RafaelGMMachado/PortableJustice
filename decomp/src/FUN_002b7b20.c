extern char D_003C36A8[];
extern void FUN_00395558(char *);
extern void FUN_0025a200(char *, int);

char *FUN_002b7b20(char *o)
{
    FUN_00395558(o);
    *(int *)(o + 4) = 0;
    *(char **)o = D_003C36A8;
    FUN_0025a200(o + 4, 0);
    *(char *)(o + 0x10) = 1;
    *(int *)(o + 8) = 0;
    *(int *)(o + 0xC) = 0;
    return o;
}
