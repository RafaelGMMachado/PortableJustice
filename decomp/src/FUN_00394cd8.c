extern char D_006EBEA0[];
extern char D_003E3DA8[];
extern char D_003FC160;
void FUN_00388640(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00394cd8(void)
{
    if (*(int *)D_006EBEA0 == 0) {
        FUN_00388640();
        FUN_00345c10(D_006EBEA0, D_003E3DA8, &D_003FC160);
    }
    return D_006EBEA0;
}
