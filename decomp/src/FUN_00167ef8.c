extern char D_003F789E;
extern char D_00575C08[];
asm(".extern D_003F7982, 2");
asm(".extern D_003F7984, 1");
extern short D_003F7982;
extern char D_003F7984;
extern int FUN_00181650(int a);
extern void FUN_001485d0(char *dst, void *src);

void FUN_00167ef8(void *src, int v, int id, char flag)
{
    if (id == -1 || FUN_00181650(id) != 0) {
        if (flag == 0) {
            if (D_003F789E != 0)
                return;
        }
        FUN_001485d0(D_00575C08, src);
        D_003F7982 = v;
        D_003F7984 = flag;
    }
}
