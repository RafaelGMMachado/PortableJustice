extern void FUN_00393d30(void **, int);
extern void *FUN_00393d48(void **);
extern void FUN_00258c18(void *);

int FUN_002601a8(void *a0, char *a1)
{
    int v = *(int *)(a1 + 4);
    void *loc = 0;
    FUN_00393d30(&loc, v);
    if (loc != 0) {
        FUN_00258c18(FUN_00393d48(&loc));
    }
    return 0;
}
