extern char D_003B7E18[];
extern void FUN_0038d2a8(char *);
extern void FUN_0025a200(char *, int);

char *FUN_0038d428(char *o)
{
    FUN_0038d2a8(o);
    *(int *)(o + 0x10) = 0;
    *(char **)(o + 0xC) = D_003B7E18;
    FUN_0025a200(o + 0x10, 0);
    return o;
}
