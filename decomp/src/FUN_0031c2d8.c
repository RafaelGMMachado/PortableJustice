/* FUN_0031c2d8: aloca a memoria livre medida por FUN_0031c358, com 0x400 bytes de guarda em 0xA5. */
#include "../include/function_names.h"
#include "../include/common.h"

extern char D_1FC0000[];
extern s32 FUN_0031c358(void);
extern char *lib_malloc(s32 size);
extern void *lib_memset(void *dst, s32 c, s32 n);

char *FUN_0031c2d8(s32 *size)
{
    s32 n;
    char *p;

    lib_memset(D_1FC0000, 0xA5, 0x1400);
    n = FUN_0031c358();
    p = lib_malloc(n + 0x400);
    lib_memset(p + n, 0xA5, 0x400);
    *size = n;
    return p;
}
