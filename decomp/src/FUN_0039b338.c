extern char D_006EC770[];
extern char D_003E91B8[];
extern char D_003FC250;
void FUN_0039b2e8(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0039b338(void)
{
    if (*(int *)D_006EC770 == 0) {
        FUN_0039b2e8();
        FUN_00345c10(D_006EC770, D_003E91B8, &D_003FC250);
    }
    return D_006EC770;
}
