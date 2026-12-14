extern char D_006EC8A0[];
extern char D_003E9FB8[];
extern char D_003FC268;
void FUN_0039bec0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0039c090(void)
{
    if (*(int *)D_006EC8A0 == 0) {
        FUN_0039bec0();
        FUN_00345c10(D_006EC8A0, D_003E9FB8, &D_003FC268);
    }
    return D_006EC8A0;
}
