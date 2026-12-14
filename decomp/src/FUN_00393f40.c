extern char D_006EBDC0[];
extern char D_003E2EF0[];
extern char D_003FC208;
void FUN_00394648(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00393f40(void)
{
    if (*(int *)D_006EBDC0 == 0) {
        FUN_00394648();
        FUN_00345c10(D_006EBDC0, D_003E2EF0, &D_003FC208);
    }
    return D_006EBDC0;
}
