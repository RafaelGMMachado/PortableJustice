extern char D_006EB770[];
extern char D_003DD008[];
extern char D_003FC1B8;
void FUN_0038acb0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00390830(void)
{
    if (*(int *)D_006EB770 == 0) {
        FUN_0038acb0();
        FUN_00345c10(D_006EB770, D_003DD008, &D_003FC1B8);
    }
    return D_006EB770;
}
