/* FUN_00119a28: le as opcoes de inicializacao (uma por texto): procura o nome da opcao e extrai os valores para as
 * variaveis de video, camera e depuracao. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Cfg Cfg;

extern f32 D_003F737C;
extern f32 D_003FAC58;
extern s32 D_003FAA60;
extern f32 D_003FAC5C;
extern f32 D_003F7D98;
extern Cfg *D_003FABF8;
extern u8 D_003F758D;
extern f32 D_003FABAC;
extern f32 D_003F855C, D_003F8558;
extern u32 D_003FB158, D_003FB154;
extern f32 D_003F8548, D_003F854C, D_003F8550;
extern f32 D_003F8564, D_003F8560;
extern s32 D_003FB168;
extern s32 D_003FABC0;
extern s32 D_003FAC64;

extern char D_003CA5A0[], D_003CA5B0[], D_003CA5C0[], D_003CA5D0[], D_003CA5E0[], D_003CA5F0[];
extern char D_003F71B8[], D_003CA618[], D_003F71C0[], D_003CA628[], D_003CA638[], D_003CA648[];
extern char D_003CA658[], D_003CA668[], D_003CA678[], D_003CA690[], D_003CA6A8[], D_003CA6B8[];
extern char D_003CA6C8[], D_003F71C8[], D_003CA6D8[], D_003CA6E8[], D_003CA700[], D_003CA718[];
extern char D_003CA728[], D_003CA748[], D_003CA758[], D_003CA770[], D_003CA780[], D_003CA798[];
extern char D_003CA7A8[], D_003CA7C0[], D_003CA7D0[], D_003CA7E8[], D_003CA7F8[], D_003CA810[];
extern char D_003CA820[], D_003CA838[], D_003CA848[], D_003CA858[], D_003CA868[], D_003F71D0[];
extern char D_003CA878[], D_003CA888[], D_003CA898[], D_003CA8B0[], D_003CA8C0[], D_003CA8D0[];
extern char D_003CA8E0[], D_003CA8F8[], D_003CA910[];

extern char *lib_strstr(const char *, const char *);          /* strstr */
extern s32 lib_sscanf(const char *, const char *, ...);       /* sscanf */
extern void FUN_00109e28(Cfg *, f32);
extern void FUN_00109e30(Cfg *, s32, s32);
extern void FUN_00109e68(Cfg *, s32, f32);
extern void FUN_00109ea8(Cfg *);
extern void FUN_00158230(s32, s32, s32, s32, s32, s32, s32, s32);
extern void FUN_00172600(s32);
extern void FUN_0017eb38(f32, f32, f32);

void FUN_00119a28(char **argv)
{
    f32 zoom;
    s32 n;
    s32 a, b, c, d, e, f, g, h;
    s32 val;
    s32 red, green, blue;
    s32 on;
    s32 dbg;
    f32 x, y, z;
    s32 i;

    D_003FAC58 = 102.0f;
    D_003F737C = 540.0f;
    D_003FAA60 = 0;
    D_003FAC5C = 0.0f;
    FUN_00172600(1);
    D_003F7D98 = -2048.0f;
    for (i = 0; argv && argv[i]; i++) {
        if (lib_strstr(argv[i], D_003CA5A0)) {
            if (lib_sscanf(argv[i], D_003CA5B0, &zoom) == 1)
                FUN_00109e28(D_003FABF8, zoom);
        } else if (lib_strstr(argv[i], D_003CA5C0)) {
            if (lib_sscanf(argv[i], D_003CA5D0, &n) == 1) {
                if (n == 2)
                    D_003FAA60 |= 0x20000000;
                else if (n == 1)
                    D_003FAA60 |= 0x4000000;
            }
        } else if (lib_strstr(argv[i], D_003CA5E0)) {
            if (lib_sscanf(argv[i], D_003CA5F0, &a, &b, &c, &d, &e, &f, &g, &h) == 8)
                FUN_00158230(a, b, c, d, e, f, g, h);
        } else if (lib_strstr(argv[i], D_003F71B8)) {
            lib_sscanf(argv[i], D_003CA618, &n);
            if (n)
                D_003FAA60 |= 0x10000000;
        } else if (lib_strstr(argv[i], D_003F71C0)) {
            lib_sscanf(argv[i], D_003CA628, &n);
            if (n)
                D_003FAA60 |= 0x400;
        } else if (lib_strstr(argv[i], D_003CA638)) {
            lib_sscanf(argv[i], D_003CA648, &n);
            D_003FAC58 = n;
        } else if (lib_strstr(argv[i], D_003CA658)) {
            lib_sscanf(argv[i], D_003CA668, &n);
            D_003FAC5C = n;
        } else if (lib_strstr(argv[i], D_003CA678)) {
            lib_sscanf(argv[i], D_003CA690, &n);
            D_003F758D = n;
        } else if (lib_strstr(argv[i], D_003CA6A8)) {
            lib_sscanf(argv[i], D_003CA6B8, &n, &val);
            FUN_00109e30(D_003FABF8, n - 1, val);
        } else if (lib_strstr(argv[i], D_003CA6C8)) {
            FUN_00109ea8(D_003FABF8);
        } else if (lib_strstr(argv[i], D_003F71C8)) {
            lib_sscanf(argv[i], D_003CA6D8, &n, &val);
            FUN_00109e68(D_003FABF8, n - 1, val);
        } else if (lib_strstr(argv[i], D_003CA6E8)) {
            lib_sscanf(argv[i], D_003CA700, &D_003FABAC);
            if (D_003FABAC > 1.0f)
                D_003FABAC = 1.0f;
            else if (D_003FABAC < 0.0f)
                D_003FABAC = 0.0f;
        } else if (lib_strstr(argv[i], D_003CA718)) {
            lib_sscanf(argv[i], D_003CA728, &red, &green, &blue, &D_003F855C);
            D_003FB158 = red | (green << 8) | (blue << 16);
        } else if (lib_strstr(argv[i], D_003CA748)) {
            lib_sscanf(argv[i], D_003CA758, &red, &green, &blue, &D_003F8558);
            D_003FB154 = red | (green << 8) | (blue << 16);
        } else if (lib_strstr(argv[i], D_003CA770)) {
            lib_sscanf(argv[i], D_003CA780, &D_003F8548);
        } else if (lib_strstr(argv[i], D_003CA798)) {
            lib_sscanf(argv[i], D_003CA7A8, &D_003F854C);
        } else if (lib_strstr(argv[i], D_003CA7C0)) {
            lib_sscanf(argv[i], D_003CA7D0, &D_003F8550);
        } else if (lib_strstr(argv[i], D_003CA7E8)) {
            lib_sscanf(argv[i], D_003CA7F8, &D_003F8564);
            D_003F8564 *= 0.0234375f;
        } else if (lib_strstr(argv[i], D_003CA810)) {
            lib_sscanf(argv[i], D_003CA820, &D_003F8560);
            D_003F8560 *= 0.0234375f;
        } else if (lib_strstr(argv[i], D_003CA838)) {
            lib_sscanf(argv[i], D_003CA848, &D_003FB168);
        } else if (lib_strstr(argv[i], D_003CA858)) {
            lib_sscanf(argv[i], D_003CA868, &D_003FABC0);
        } else if (lib_strstr(argv[i], D_003F71D0)) {
            lib_sscanf(argv[i], D_003CA878, &D_003F737C);
        } else if (lib_strstr(argv[i], D_003CA888)) {
            lib_sscanf(argv[i], D_003CA898, &on);
            FUN_00172600(on == 1);
        } else if (lib_strstr(argv[i], D_003CA8B0)) {
            lib_sscanf(argv[i], D_003CA8C0, &dbg);
            if (dbg)
                D_003FAC64 = 1;
        } else if (lib_strstr(argv[i], D_003CA8D0)) {
            lib_sscanf(argv[i], D_003CA8E0, &x, &y, &z);
            FUN_0017eb38(x, y, z);
        } else if (lib_strstr(argv[i], D_003CA8F8)) {
            lib_sscanf(argv[i], D_003CA910, &D_003F7D98);
        }
    }
}
