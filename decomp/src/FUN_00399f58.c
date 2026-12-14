extern char D_006EC560[];
extern char D_003E6470[];
extern char D_003FC210;
void FUN_003956d8(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00399f58(void)
{
    if (*(int *)D_006EC560 == 0) {
        FUN_003956d8();
        FUN_00345c10(D_006EC560, D_003E6470, &D_003FC210);
    }
    return D_006EC560;
}
