#include "../include/function_names.h"
#include "../include/common.h"

extern char D_003F6E50[];
extern char *D_003A51F8[];

extern void lib_memset(void *p, s32 v, s32 n);
extern void lib_sprintf(void *buf, char *fmt, char *s, s32 n);
extern s32 FUN_001715b0(void *buf);
extern void FUN_001c87a0(s32 a, s32 b);

static inline s32 *imax(s32 *a, s32 *b) { return (*a < *b) ? b : a; }
static inline s32 *imin(s32 *a, s32 *b) { return (*b < *a) ? b : a; }

void FUN_001110e8(void *unused, s32 count, s32 x)
{
    char buf[0x14];
    s32 lo = 1;
    s32 hi = 7;
    s32 i;
    s32 j;

    x = *imin(imax(&lo, &x), &hi);
    for (i = 0; i < 6; i++) {
        lib_memset(buf, 0, 0x14);
        lib_sprintf(buf, D_003F6E50, D_003A51F8[i], x);
        for (j = 0; j < count; j++) {
            if (FUN_001715b0(buf) == 0) {
                FUN_001c87a0(0, 0xC);
                return;
            }
        }
    }
}
