extern char D_006EC8B0[];
extern char D_003EA038[];
extern char D_003FC268;
void FUN_0039bec0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0039c368(void)
{
    if (*(int *)D_006EC8B0 == 0) {
        FUN_0039bec0();
        FUN_00345c10(D_006EC8B0, D_003EA038, &D_003FC268);
    }
    return D_006EC8B0;
}
