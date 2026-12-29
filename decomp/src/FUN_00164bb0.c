#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;

extern u8 D_003F5A81[];
extern char D_003F77F8[];
extern char D_003F7800[];
extern s32 lib_strcasecmp(const char *a, const char *b);

/* tolower da newlib: 1 = maiúscula */
static inline s32 lower_(s32 c) { return (D_003F5A81[c] & 1) ? c + 0x20 : c; }

/* Converte o nome de um botão ("ru", "l1", "select"...) na máscara do controle. */
s32 FUN_00164bb0(const s8 *s)
{
    if (s == 0 || *s == 0) {
        return -1;
    }
    if (*s == 'r' || *s == 'R') {
        switch (lower_(s[1])) {
        case 'u':
            return 0x10;
        case 'd':
            return 0x40;
        case 'l':
            return 0x80;
        case 'r':
            return 0x20;
        case '1':
            return 8;
        case '2':
            return 2;
        case '3':
            return 0x400;
        default:
            return -1;
        }
    }
    if (*s == 'l' || *s == 'L') {
        switch (lower_(s[1])) {
        case 'u':
            return 0x1000;
        case 'd':
            return 0x4000;
        case 'l':
            return 0x8000;
        case 'r':
            return 0x2000;
        case '1':
            return 4;
        case '2':
            return 1;
        case '3':
            return 0x200;
        default:
            return -1;
        }
    }
    if (lib_strcasecmp((const char *)s, D_003F77F8) != 0) {
        return lib_strcasecmp((const char *)s, D_003F7800) ? -1 : 0x100;
    }
    return 0x800;
}
