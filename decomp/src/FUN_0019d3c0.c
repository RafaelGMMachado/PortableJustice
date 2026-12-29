#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
extern char D_003D2AC8[];
extern char D_00682340[];
extern u8 D_003F5A81[];
void debug_print(int a0, int a1, ...);
s32 lib_strcmp(const char *, const char *);
char *lib_strcpy(char *, const char *);
s32 lib_strlen(const char *);

static inline s32 *imax(s32 *a, s32 *b) { return *a < *b ? b : a; }
static inline s32 *imin(s32 *a, s32 *b) { return *b < *a ? b : a; }
static inline s32 lower(s32 c) { return (D_003F5A81[c] & 1) ? c + 0x20 : c; }

void FUN_0019d3c0(const char *name, s32 value)
{
    char key[0x100];
    s32 lo, hi;
    char *p;

    debug_print(4, (s32)(__SIZE_TYPE__)D_003D2AC8, name, value);
    lo = -0x80;
    value = *imax(&value, &lo);
    hi = 0x7F;
    value = *imin(&value, &hi);
    lib_strcpy(key, name);
    for (p = key; *p; p++)
        *p = lower(*p);
    for (p = D_00682340; *p; p += lib_strlen(p) + 2)
        if (!lib_strcmp(p, key))
            goto found;
    lib_strcpy(p, key);
found:
    p += lib_strlen(p) + 1;
    *p = value;
    asm("");
}
