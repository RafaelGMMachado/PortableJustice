extern int D_003FC0C8;
asm(".extern D_003FC0C8, 4");
extern int D_006E9D38[];
extern char D_003CB0F8[];
int *FUN_00381d38(void);
void FUN_00345c10(void *, char *, void *);

int *FUN_00381d78(void)
{
    if (!D_006E9D38[0]) {
        FUN_00381d38();
        FUN_00345c10(D_006E9D38, D_003CB0F8, &D_003FC0C8);
    }
    return D_006E9D38;
}
