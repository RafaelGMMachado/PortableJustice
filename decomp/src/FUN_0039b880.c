asm(".extern D_003FC258, 8");
extern char D_006EC820[];
extern char D_003E99E8[];
extern char D_003FC258[8];
extern void FUN_0039b700(void);
extern void FUN_00345c10(void *, char *, void *);

void *FUN_0039b880(void)
{
    if (*(int *)D_006EC820 == 0) {
        FUN_0039b700();
        FUN_00345c10(D_006EC820, D_003E99E8, D_003FC258);
    }
    return D_006EC820;
}
