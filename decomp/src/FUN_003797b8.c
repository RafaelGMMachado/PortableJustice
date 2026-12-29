#include "../include/function_names.h"
#include "../include/common.h"

#ifdef __mips__
typedef char *va_list;
#else
typedef __builtin_va_list va_list;
#endif

struct Reent;

typedef struct {
    char pad00[0x54];
    struct Reent *data;
} File;

s32 lib_vfprintf_r(struct Reent *r, File *fp, const char *fmt, va_list ap); /* _vfprintf_r */
s32 lib_vfiprintf_r(struct Reent *r, File *fp, const char *fmt, va_list ap); /* _vfiprintf_r */

/* vfprintf: usa a versão com ponto flutuante só se o formato pedir */
s32 FUN_003797b8(File *fp, const char *fmt, va_list ap) {
    const char *p;

    for (p = fmt; *p; p++) {
        if (*p == '%' && p[1]) {
            p++;
            while (*p < 'A' && p[1])
                p++;
            switch (*p) {
            case 'E':
            case 'G':
            case 'L':
            case 'e':
            case 'f':
            case 'g':
                return lib_vfprintf_r(fp->data, fp, fmt, ap);
            }
        }
    }
    return lib_vfiprintf_r(fp->data, fp, fmt, ap);
}
