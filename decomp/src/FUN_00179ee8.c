#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

extern u8 D_003F5A81[];
extern s8 D_005CD920[];

extern void lib_strcpy(s8 *, const s8 *);
extern s32 lib_strcmp(const s8 *, const s8 *);
extern s32 lib_strlen(const s8 *);
extern void FUN_0017a110(s8 *, s8 *, s32);
extern void FUN_00179c80(void);

static inline const s32 *imin(const s32 *a, const s32 *b)
{
    return *b < *a ? b : a;
}

static inline const s32 *imax(const s32 *a, const s32 *b)
{
    return *a < *b ? b : a;
}

static inline void at_least(s32 *x, s32 lo)
{
    *x = *imax(x, &lo);
}

static inline void at_most(s32 *x, s32 hi)
{
    *x = *imin(x, &hi);
}

static inline s32 low(s32 c)
{
    return (D_003F5A81[c] & 1) ? c + 0x20 : c;
}

void FUN_00179ee8(const s8 *name, s32 value, s32 save)
{
    s8 buf[0x100];
    s8 *s;

    at_least(&value, -0x80);
    at_most(&value, 0x7F);
    lib_strcpy(buf, name);
    for (s = buf; *s; s++) {
        *s = low(*s);
    }
    for (s = D_005CD920; *s; s += lib_strlen(s) + 2) {
        if (lib_strcmp(s, buf) == 0) {
            s += lib_strlen(s) + 1;
            if (*s == value) {
                return;
            }
            *s = value;
            goto done;
        }
    }
    FUN_0017a110(s, buf, value);
done:
    if (save) {
        FUN_00179c80();
    }
}
