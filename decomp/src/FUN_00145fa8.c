#include "../include/function_names.h"
#include "../include/common.h"

extern u8 D_003F5A81[];
extern const char D_003CB9B0[];
extern s8 D_004D5A80[];
extern s32 lib_sprintf(s8 *buf, const char *fmt, ...);

static inline s32 upper(s32 c) { return (D_003F5A81[c] & 2) ? c - 0x20 : c; }

/* Monta o nome em D_004D5A80 e passa para maiusculas a partir do 8o caractere. */
s8 *FUN_00145fa8(const char *name)
{
    s8 *p;

    lib_sprintf(D_004D5A80, D_003CB9B0, name);
    for (p = D_004D5A80 + 7; *p; p++)
        *p = upper(*p);
    return D_004D5A80;
}
