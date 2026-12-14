extern char D_006EA3D0[];
extern char D_003E3DC0[];
extern char D_003E3DD0[];
void FUN_00388410(void);
void *FUN_003887f0(void);
void FUN_00345be8(void *, char *, char *, int);

void *FUN_00394d30(void)
{
    if (*(int *)D_006EA3D0 == 0) {
        FUN_00388410();
        FUN_003887f0();
        FUN_00345be8(D_006EA3D0, D_003E3DC0, D_003E3DD0, 2);
    }
    return D_006EA3D0;
}
