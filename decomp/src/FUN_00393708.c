extern char D_006EBCD0[];
extern char D_003E09C0[];
extern char D_003FC1B0;
void FUN_0038ac70(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00393708(void)
{
    if (*(int *)D_006EBCD0 == 0) {
        FUN_0038ac70();
        FUN_00345c10(D_006EBCD0, D_003E09C0, &D_003FC1B0);
    }
    return D_006EBCD0;
}
