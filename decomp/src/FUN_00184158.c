extern void FUN_00184030(int, int *, int);

int FUN_00184158(int a)
{
#ifdef __mips__
    int x;
    FUN_00184030(a, &x, 2);
    return x;
#else
    int x[2]; /* a lista termina em zero: um a mais */
    FUN_00184030(a, x, 2);
    return x[0];
#endif
}
