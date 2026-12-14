extern char D_006EB630[];
extern char D_003DC2A8[];
extern char D_003FC1B8;
void FUN_0038acb0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0038fa70(void)
{
    if (*(int *)D_006EB630 == 0) {
        FUN_0038acb0();
        FUN_00345c10(D_006EB630, D_003DC2A8, &D_003FC1B8);
    }
    return D_006EB630;
}
