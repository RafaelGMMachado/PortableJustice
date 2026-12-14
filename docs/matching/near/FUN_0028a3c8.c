extern char D_003BF1A8[];
extern void FUN_0027e0d8(void *, int);

char *FUN_0028a3c8(char *o, int a1, int a2)
{
    FUN_0027e0d8(o, a1);
    *(int *)(o + 0x14) = a2;
    *(char **)(o + 0x10) = D_003BF1A8;
    return o;
}
