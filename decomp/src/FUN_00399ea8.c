extern char D_006EC540[];
extern char D_003E6440[];
extern char D_003FC180;
void FUN_00388770(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00399ea8(void)
{
    if (*(int *)D_006EC540 == 0) {
        FUN_00388770();
        FUN_00345c10(D_006EC540, D_003E6440, &D_003FC180);
    }
    return D_006EC540;
}
