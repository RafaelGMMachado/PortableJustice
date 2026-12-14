asm(".extern D_003FC0C8, 8");
extern char D_006EA200[];
extern char D_003CB868[];
extern char D_003FC0C8[8];
extern void FUN_00381d38(void);
extern void FUN_00345c10(void *, char *, void *);

void *FUN_003834e0(void)
{
    if (*(int *)D_006EA200 == 0) {
        FUN_00381d38();
        FUN_00345c10(D_006EA200, D_003CB868, D_003FC0C8);
    }
    return D_006EA200;
}
