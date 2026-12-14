extern char D_006EB890[];
extern char D_003DDAA8[];
extern char D_003FC1B0;
void FUN_0038ac70(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00391350(void)
{
    if (*(int *)D_006EB890 == 0) {
        FUN_0038ac70();
        FUN_00345c10(D_006EB890, D_003DDAA8, &D_003FC1B0);
    }
    return D_006EB890;
}
