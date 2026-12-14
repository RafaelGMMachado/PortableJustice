extern void FUN_0017c7e8(int);

void FUN_002946b8(int *p)
{
    int i = 0x3A;
    do {
        FUN_0017c7e8(*p);
        i--;
        *p = 0;
        p++;
    } while (i >= 0);
}
