extern char D_006EBDD0[];
extern char D_003E2F08[];
extern char D_003FC160;
void FUN_00388640(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00393f98(void)
{
    if (*(int *)D_006EBDD0 == 0) {
        FUN_00388640();
        FUN_00345c10(D_006EBDD0, D_003E2F08, &D_003FC160);
    }
    return D_006EBDD0;
}
