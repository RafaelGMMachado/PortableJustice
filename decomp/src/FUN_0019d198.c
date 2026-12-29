#include "../include/function_names.h"
extern int amx_GetAddr(int a, int b, int *out);
extern void FUN_00325e48(int a, unsigned *out);
extern void amx_GetString(char *dst, int a, int b);
extern void lib_strncpy(char *dst, int src, int n);

char *FUN_0019d198(char *dst, int id, int src)
{
    int v;
    unsigned n;
    *dst = 0;
    if (id != 0) {
        if (amx_GetAddr(id, src, &v) != 5) {
            if ((unsigned)(v + 0xFFF00000) > 0x7F00000) {
                if ((unsigned)(v - -0x90000000) > 0x4000) {
                    goto out;
                }
            }
            FUN_00325e48(v, &n);
            if (n < 0x100) {
                amx_GetString(dst, v, 0);
            }
        }
    } else {
        lib_strncpy(dst, src, 0x100);
    }
out:
    return dst;
}
