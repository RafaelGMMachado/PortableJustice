#include "../include/function_names.h"
#include "../include/common.h"

#ifdef __mips__
typedef char *va_list;
#define va_start(ap, last) ((ap) = (char *)__builtin_next_arg(last) - 40) /* 5 registradores variáveis (a3, t0-t3) */
#define va_end(ap) ((void)0)
#else
typedef __builtin_va_list va_list;
#define va_start(ap, last) __builtin_va_start(ap, last)
#define va_end(ap) __builtin_va_end(ap)
#endif

typedef struct {
    u8 *p;
    s32 r;
    s32 w;
    s16 flags;
    s16 file;
    u8 *bf_base;
    s32 bf_size;
    s32 pad18[15];
    void *data;
    s32 pad58[2];
} File;

extern void *D_003B073C;
s32 FUN_003797b8(File *f, const char *fmt, va_list ap);

s32 lib_snprintf(char *str, u32 size, const char *fmt, ...) {
    File f;
    va_list ap;
    s32 n;

    f.flags = 0x208;
    f.bf_base = f.p = (u8 *)str;
    f.bf_size = f.w = size;
    f.data = D_003B073C;
    va_start(ap, fmt);
    n = FUN_003797b8(&f, fmt, ap);
    va_end(ap);
    if ((u32)n < size)
        *f.p = 0;
    else if ((u32)n > size)
        n = -1;
    return n;
}
