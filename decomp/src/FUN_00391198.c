extern char D_006EB860[];
extern char D_003DD908[];
extern char D_003FC1B8;
void FUN_0038acb0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00391198(void)
{
    if (*(int *)D_006EB860 == 0) {
        FUN_0038acb0();
        FUN_00345c10(D_006EB860, D_003DD908, &D_003FC1B8);
    }
    return D_006EB860;
}
