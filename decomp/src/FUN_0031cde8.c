asm(".extern D_003F9EB0, 1");
extern char D_003F7D52;
extern char D_003F9EB0;
void FUN_0031cde8(int v, int *flag, int *out) {
    if (D_003F7D52 != 0) {
        *flag = 0;
        *out = 0;
        return;
    }
    if (v < D_003F9EB0) {
        *flag = 0;
        *out = v;
        return;
    }
    *flag = 1;
    *out = v - D_003F9EB0;
}
