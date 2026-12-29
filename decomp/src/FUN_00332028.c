extern void FUN_003285b0(void *o);
extern void FUN_00332418(void *o, int i, int x);

void FUN_00332028(void *o, unsigned short n)
{
    unsigned short i;

    FUN_003285b0(o);
    for (i = 0; i <= n; i++) {
        FUN_00332418(o, i, 0);
    }
}
