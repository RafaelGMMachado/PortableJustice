extern char D_006EBBC0[];
extern char D_003DFD68[];
extern char D_003FC1B8;
void FUN_0038acb0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00392dc0(void)
{
    if (*(int *)D_006EBBC0 == 0) {
        FUN_0038acb0();
        FUN_00345c10(D_006EBBC0, D_003DFD68, &D_003FC1B8);
    }
    return D_006EBBC0;
}
