extern char D_006EBDA0[];
extern char D_003E2EC0[];
extern char D_003FC150;
void FUN_00388410(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00393e90(void)
{
    if (*(int *)D_006EBDA0 == 0) {
        FUN_00388410();
        FUN_00345c10(D_006EBDA0, D_003E2EC0, &D_003FC150);
    }
    return D_006EBDA0;
}
