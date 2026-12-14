asm(".extern D_003FC0C8, 8");
extern char D_006E9ED0[];
extern char D_003CB380[];
extern char D_003FC0C8[8];
extern void FUN_00381d38(void);
extern void FUN_00345c10(void *, char *, void *);

void *FUN_003824a8(void)
{
    if (*(int *)D_006E9ED0 == 0) {
        FUN_00381d38();
        FUN_00345c10(D_006E9ED0, D_003CB380, D_003FC0C8);
    }
    return D_006E9ED0;
}
