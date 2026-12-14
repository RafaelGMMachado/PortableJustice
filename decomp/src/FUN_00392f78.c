extern char D_006EBBF0[];
extern char D_003E0038[];
extern char D_003FC1B0;
void FUN_0038ac70(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00392f78(void)
{
    if (*(int *)D_006EBBF0 == 0) {
        FUN_0038ac70();
        FUN_00345c10(D_006EBBF0, D_003E0038, &D_003FC1B0);
    }
    return D_006EBBF0;
}
