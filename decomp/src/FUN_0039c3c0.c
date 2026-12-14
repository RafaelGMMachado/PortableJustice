extern char D_006EC8C0[];
extern char D_003EA0A8[];
extern char D_003FC268;
void FUN_0039bec0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0039c3c0(void)
{
    if (*(int *)D_006EC8C0 == 0) {
        FUN_0039bec0();
        FUN_00345c10(D_006EC8C0, D_003EA0A8, &D_003FC268);
    }
    return D_006EC8C0;
}
