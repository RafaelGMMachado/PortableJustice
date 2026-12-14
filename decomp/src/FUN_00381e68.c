asm(".extern D_003FC0C8, 8");
extern char D_006E9D68[];
extern char D_003CB158[];
extern char D_003FC0C8[8];
extern void FUN_00381d38(void);
extern void FUN_00345c10(void *, char *, void *);

void *FUN_00381e68(void)
{
    if (*(int *)D_006E9D68 == 0) {
        FUN_00381d38();
        FUN_00345c10(D_006E9D68, D_003CB158, D_003FC0C8);
    }
    return D_006E9D68;
}
