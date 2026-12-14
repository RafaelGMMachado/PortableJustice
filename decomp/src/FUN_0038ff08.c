extern char D_006EB690[];
extern char D_003DC6E0[];
extern char D_003FC1B8;
void FUN_0038acb0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0038ff08(void)
{
    if (*(int *)D_006EB690 == 0) {
        FUN_0038acb0();
        FUN_00345c10(D_006EB690, D_003DC6E0, &D_003FC1B8);
    }
    return D_006EB690;
}
