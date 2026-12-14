extern char D_006EBEE8[];
extern char D_003E3E68[];
extern char D_003FC148;
void FUN_003883d0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00395138(void)
{
    if (*(int *)D_006EBEE8 == 0) {
        FUN_003883d0();
        FUN_00345c10(D_006EBEE8, D_003E3E68, &D_003FC148);
    }
    return D_006EBEE8;
}
