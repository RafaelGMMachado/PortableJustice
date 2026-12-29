#include "../include/function_names.h"
#include "../include/common.h"

extern char D_003D1C80[];
extern void debug_print(s32 level, const char *msg, ...);
extern s32 FUN_00183e20(void *self, s32 n);
#ifdef __mips__
extern s32 lib_strlen(void);
#else /* o nome sobra em $a0 */
extern s32 lib_strlen(void *);
#define FUN_003751d8() FUN_003751d8(name)
#endif
extern s32 lib_strcasecmp(void *name, void *other);
extern void *D_005EBA28[];
extern s32 D_005EC228[];

void FUN_00184030(void *name, s32 *out, s32 max) {
    s32 count = 0;
    s32 i;
    s32 *p;

    i = FUN_00183e20(name, lib_strlen());
    p = out;
    while (D_005EBA28[i] != 0) {
        if (lib_strcasecmp(name, D_005EBA28[i]) == 0 && D_005EC228[i] != 0) {
            out[count++] = D_005EC228[i];
            if (count == max - 1) {
                break;
            }
        }
        i = (i + 1) & 0x1FF;
    }
    if (count == 0) {
        debug_print(0x80, D_003D1C80, name);
    }
    out[count] = 0;
}
