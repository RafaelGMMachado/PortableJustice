extern char D_003C2F80[];
extern void FUN_00395600(char *);

char *FUN_002bf958(char *o)
{
    FUN_00395600(o);
    *(char **)o = D_003C2F80;
    *(float *)(o + 8) = 1.0f;
    *(int *)(o + 4) = 0;
    return o;
}
