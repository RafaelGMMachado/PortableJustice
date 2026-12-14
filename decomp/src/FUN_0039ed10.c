extern char D_006E9D08[];
extern char D_003EBB08[];
extern char D_003FC0C0;
void FUN_00381170(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0039ed10(void)
{
    if (*(int *)D_006E9D08 == 0) {
        FUN_00381170();
        FUN_00345c10(D_006E9D08, D_003EBB08, &D_003FC0C0);
    }
    return D_006E9D08;
}
