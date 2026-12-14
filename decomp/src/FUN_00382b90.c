asm(".extern D_003FC0C8, 8");
extern char D_006EA030[];
extern char D_003CB580[];
extern char D_003FC0C8[8];
extern void FUN_00381d38(void);
extern void FUN_00345c10(void *, char *, void *);

void *FUN_00382b90(void)
{
    if (*(int *)D_006EA030 == 0) {
        FUN_00381d38();
        FUN_00345c10(D_006EA030, D_003CB580, D_003FC0C8);
    }
    return D_006EA030;
}
