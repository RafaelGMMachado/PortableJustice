asm(".extern D_003F7B28, 4");
typedef struct { char name[0x10]; char *path; int flags; char pad[0x10]; } E;
extern int D_003F7B28;
extern char D_003D0600[];
extern E D_005ADA50[];
int FUN_00374f74(void *, char *);
char *FUN_00176ec0(char *);
void *FUN_00175c30(char *, char *, int);
void FUN_00380ec0(int, char *, char *);
void *FUN_00176f38(char *name, char *sub, int warn)
{
    char *file = 0;
    int i;
    void *res;

    for (i = 0; i < D_003F7B28; i++) {
        if (FUN_00374f74(D_005ADA50[i].name, name) == 0) {
            if (D_005ADA50[i].flags & 1) {
                if (FUN_00374f74(D_005ADA50[i].path, sub) == 0) return D_005ADA50[i].path + 0x100;
            } else {
                file = D_005ADA50[i].path;
                break;
            }
        }
    }
    if (!file) {
        file = FUN_00176ec0(name);
        if (!file) return 0;
    }
    res = FUN_00175c30(file, sub, warn);
    if (res) return *(void **)((char *)res + 4);
    if (warn) FUN_00380ec0(2, D_003D0600, name);
    return 0;
}
